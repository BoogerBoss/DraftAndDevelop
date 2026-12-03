# Pre-snap reads catalogue (offence, defence, special teams, game management)

Purpose: a broad checklist of everything that happens between "play call received" and "ball snapped" in NFL and Power-conference college football, 2015-2026, so the sim's pre-snap model can be audited for gaps. Breadth over depth.

Compiled 2026-12-02. Older or fading items are tagged **[older]**. College-only or NFL-only items are tagged **[NCAA]** / **[NFL]**.

## How to read an entry

Each item gives: **Who** does it / **Cue** (what they read) / **Action** (the call or adjustment) / **Freq** (how often, with a source where a public figure exists) / **Changes** (what it alters on the play).

- **Freq tags.** `[src]` means a public number with a source in the list at the end. `[est]` means a rough estimate from coaching consensus or film-breakdown descriptions, with no public stat behind it. Treat `[est]` as an order of magnitude only.
- **Sources** are numbered **S1, S2...** and listed at the end. Items with no S-number are standard coaching vocabulary that appears across clinic material, so no single source is cited.

---

## 0. Headline numbers (the few public frequencies that exist)

| Metric | Value | Source |
|---|---|---|
| Plays with any pre-snap shift or motion, NFL | 37.6% (2014), 38.0% (2015), 43.0% (2018), 50.0% (2020), 55.4% (2022), 56.4% (2023), 61.5% (2024), 63.9% (2025); 11 straight yearly increases | S1 (PFF) |
| Motion by situation, 2025 | 72% of 1st-quarter plays, 54% of 4th-quarter plays, 41% of two-minute plays; more than 75% of screens | S1 |
| Team extremes | BUF 80% (2025 high); MIA about 83.5% under McDaniel; NYG the only team under 50% in 2025; DEN 41% in 2024 | S1 |
| Motion *at the snap* (player still moving when ball snapped) | 4% of plays (2017) to 22% (2023), league average. MIA was the only team above 80% for any motion in 2023; PHI lowest at about 11% motion | S2, S3 (ESPN Stats & Info, via The Ringer) |
| Completion % with vs without motion, 2025 | 64.9% vs 59.7% | S1 |
| Motion's share of offensive penalties | Motion on 64% of plays but only 54% of offensive penalties (it does not cause extra flags) | S1 |
| Time from motion start to snap (motion-at-snap pass plays, 2022) | Median 17 frames, about 1.7 s; 95% within 5.0 s. *Less variable* QB snap timing is linked to *more* defensive havoc. Mahomes, Brady and Allen are the most variable | S4 |
| Coverage disguise | About 30% of snaps (mid-2020s), up about 6 points from 2023. Safety rotation on 30.2% of 2025 snaps (32.8% in preseason) | S5, S6 |
| Two-high shells on pass attempts | 44% (2019) to 63% (2024); every defence above 30% two-high in 2025 | S7 |
| Closed-post (1-high) coverages | About 55% of snaps in one season, moving toward 60% the next (closed-post resurgence) | S5 |
| Blitz rate | About 33% of dropbacks, steady for several years (PFF). Pressure rate when blitzing was 42.3%, highest since 2017 | S8 |
| Man vs zone (motion plays, 2024 weeks 1-9) | About 25% man, 75% zone | S9 |
| Personnel / package | Nickel about 66% or less of snaps, base about 24% (one recent season) | S5 |
| No-huddle | About 12.1% of plays (2024), 9.9% (2025) | S10 (PFF, paywalled) |
| Pre-snap flags, NFL, 2025 (2024) | False start 654 (678); neutral zone infraction 75 (92); encroachment 34 (33). NZI was 143 in 2018 | S11 (Pro-Football-Reference) |
| Coach-to-player radio | One green-dot player per side. Cuts off at 15 s on the play clock or at the snap. NFL QBs since 1994, defence since 2008; FBS from 2024, with 18 video-only tablets | S12, S13 |
| Kickoff (NFL) | Dynamic kickoff from 2024. From 2025 the touchback comes out to the 35 and the trailing team may declare onside at any time. Return rate 32.8% (2024) to 74.5% (2025). Onside recovery about 5-6% over the last three years | S14, S15 |
| Fake punts | Under 1% of punts (177 of about 22,000 in one play-by-play study); fake runs on 4th-and-3 or shorter convert 68-75% | S16 |
| Punts per team-game | 4.2 (2023), 3.8 (2024), 3.5 (2025) | S17 |
| QB under centre | 31.9% of plays over five seasons, rising in 2025-26 | S18, S19 |

There is **no public league-wide audible rate.** There are also no public numbers for protection-check rate, Cover 0 rate, or check-with-me rate (S20 found none). Sim tuning for these has to be estimated.

---

## 1. OFFENCE

### 1.1 Huddle, play-call delivery and getting set

- **Play-call delivery.**
  - Who: OC to QB by radio. The radio cuts off at 15 s, so the QB repeats the call in the huddle, or uses wristband numbers or signals with no huddle.
  - Freq: every play.
  - Changes: how much time is left for line adjustments. Fox's estimate is about 15 s left at the line after the huddle and personnel checks (S21).
  - **[NCAA]** Before 2024, college sent plays in with sideline signboards, hand signals and wristbands. Signal stealing was the driver for helmet radios (S13).
- **Two-play call / "check-with-me".**
  - Who: QB.
  - Cue: the defensive look, e.g. the box count or the shell.
  - Action: the huddle call carries two plays (often one run and one pass, or two passes for different coverages). The QB picks one at the line with a code word ("Kill, kill" in many Shanahan- or Gruden-tree and other offences; or colour plus number). Pure "check-with-me" means the QB calls the whole play at the line.
  - Freq: [est] some form of kill or two-play call on roughly 15-35% of early-down plays for teams that use it heavily. Peyton-Manning-era Colts and Broncos are the extreme, with the QB choosing most plays **[older]**.
  - Changes: the run/pass choice, which concept is run, and which side it goes to.
- **Personnel and formation recognition by the defence.** Covered in 2.1; the offence's counterpart is substitution tempo (1.9).
- **Getting set: the one-second rule [NFL].** After a shift, all 11 must be set for one full second before the snap. Only one player may be in motion at the snap, and he cannot be moving forward. **[NCAA]** has the same set requirement. These rules shape how motion-at-snap and shift timing must work.
- **Line of scrimmage rules.** Seven on the line, eligibility by numbering and position, and "covering up" a TE or WR. Changes which players are eligible. A "covered" receiver makes the end man ineligible, a pre-snap tell defences check.

### 1.2 QB pre-snap defensive reads (the shell and the box)

- **Safety shell: MOFC vs MOFO (middle of field closed or open; 1-high vs 2-high).**
  - Who: QB first, then WRs (on option routes) and backs.
  - Cue: how many deep safeties and where. Depth: 12-15 yds suggests 2-high zone; 8-10 yds at the hash suggests a robber or rotation. Width: on or inside the hash.
  - Action: picks the side or concept for the read (e.g. MOFO leads to a middle read or seams; MOFC leads to outside-leverage throws or isolation). Sets the protection and progression starting point.
  - Freq: every dropback. Two-high is now the majority look on pass attempts, 63% in 2024 (S7).
  - Changes: the progression, hot routes and option-route conversions. See the companion research "Route conversions by coverage technique".
- **Safety alignment detail.**
  - Cue: a safety rolled down to the TE side or the field; a safety at 10 yds over the slot (robber/buzz/sky); safety width outside the hash suggesting Cover 2 or Tampa 2; a single safety off-centre (shading toward the passing strength, a 3x1 tell); stance and feet (pedal-ready vs a downhill tilt).
  - Changes: the coverage guess, e.g. Cover 3 Buzz vs Cover 1 Robber vs Quarters.
- **Corner leverage and depth.**
  - Who: QB and WRs.
  - Cue: press vs off (7+ yds); inside vs outside shade; eyes on the QB (zone) vs eyes on the WR (man); "bail" or soft-squat technique; a tight hip turn.
  - Action: hitches, quicks or fades vs press; slants vs outside shade; hot-route changes.
  - Changes: route conversions and the throw window.
- **Box count / "numbers".**
  - Who: QB (and OC by radio in college up-tempo offences).
  - Cue: defenders inside the tackle box, about 5-6 yds deep and within the TEs, vs blockers. A safety in the box makes "+1".
  - Action: run into a light box (6-man box vs 6 blockers), throw vs a loaded box (7-8+), or check the run to the bubble or now side.
  - Freq: every RPO and run call with a kill attached. RPO use peaked around 2018-21 and has dipped since (S18).
  - Changes: run/pass choice, run direction, and whether the RPO "pre-snap read" side is used. RPOs have both pre-snap and post-snap reads.
- **Leverage count / "grass" count on the perimeter.**
  - Who: QB and slot WR.
  - Cue: defenders outside the box vs receivers (3 vs 2 = no bubble). Overhang depth and width; apex vs walled alignment.
  - Action: throw the "now", bubble or tunnel screen, or alert a quick game to the open side.
  - Changes: free-access RPOs and perimeter screens.
- **Pressure indicators.**
  - Who: QB, C, RB.
  - Cue: linebackers walked up into A or B gaps (mugged); safeties creeping down; a corner close to the line from the boundary; depth of the second level; a DB "cheating" his feet; the time on the play clock when defenders start to creep; a nickel inching inside.
  - Action: change the protection (slide toward pressure, or "Mike" a different defender), keep the TE or RB in, set a hot or sight adjust, or quick-snap to catch the defence moving.
  - Freq: [est] pressure shows in some form on roughly 40-50% of dropbacks. True blitz about 33% (S8).
  - Changes: the protection and the hot answer.
- **Zero-blitz alert ("Zero!", "Alert zero").**
  - Who: QB (sometimes WRs or C).
  - Cue: no deep safety; all DBs in press or locked; the box overloaded so rushers exceed blockers.
  - Action: (a) a fade, hot slant or quick concept to a "built-in hot"; (b) max protect with a TE and back staying in; (c) a "sight" or "now" check; (d) a run check vs zero (run to a spot with no free hitter); (e) wide receiver splits widened to create space.
  - Freq: Cover 0 is rare league-wide; [est] about 3-6% of dropbacks, higher on 3rd-and-short and in the red zone. Team example: CHI 5.6% (2025 regular season) vs 14.4% in preseason (S6).
  - Changes: progression and protection. A defensive "spin to Cover 0" from a 2-high shell is the counter (S22).
- **Press alert.**
  - Who: QB and WRs.
  - Cue: corners in press on the outside.
  - Action: back-shoulder, fade, quick slant or release-technique alert. Widen or tighten the WR split.
- **Cover 2 or 2-Read hole alert; Quarters "bender" alert; Tampa 2 middle-runner alert.**
  - Who: QB.
  - Cue: the shell (2-high) and the depth and leverage of the safeties and corners. In Quarters the safety is at about 10-12 yds with eyes in the backfield.
  - Action: option routes convert. Seams split safeties; a turn-in or "bang 8" vs Quarters.
  - Changes: progression order.
- **Identify the "rat" or "hole" defender (Cover 1 robber) and the "lurk".**
  - Who: QB.
  - Cue: a linebacker or safety at 8-12 yds in the middle with no man responsibility.
  - Action: change crossers to an over, go away from the rat, or check to a pick concept.
- **Leverage on the No. 2 / No. 3 receiver (slot and inside receivers).**
  - Who: QB and slots.
  - Cue: the nickel or apex defender inside vs outside, depth, and whether he is in press.
  - Action: option-route conversion (sit vs zone, break away from leverage vs man).
- **Stance, weight and eye tells on the defence.** See 4.
- **Pre-snap "best throw" or "pre-snap read" picking a side.**
  - Who: QB.
  - Action: a "half-field read" set by the shell. Common in Coryell and Air Raid families; e.g. Air Raid "Mesh" or "Y-Cross" sides chosen pre-snap.
  - Changes: which half of the field the QB reads.

### 1.3 Protection calls (pass) and Mike ID

- **Mike / "point" identification.**
  - Who: C in most NFL systems; the QB can override ("QB sets the Mike"). Peyton Manning and Aaron Rodgers famously set it themselves. Michigan's "Always Mike before you hike" is a college fan-site example (S23).
  - Cue: the front, the linebacker count and depth, any walked-up linebacker; pressure threats; who is the most dangerous rusher; numbering convention (count from the middle or from the strength side).
  - Action: point to a defender with a code ("52 is the Mike!", "Mike 54", "Will is Mike"). The OL slide and RB responsibilities key off this point.
  - Freq: virtually every dropback (S24).
  - Changes: which gaps the OL own, which defender the RB checks, and who is "free" (the QB's hot or sight responsibility).
- **Slide direction call ("Rip/Liz", "Ram/Lou", "Scat", "Jet", "Dash", "Gun 50/60").**
  - Who: C or QB.
  - Cue: where the extra or most dangerous rusher is; the passing strength or blitz side; whether the weak edge is a wide-9.
  - Action: slide the line (full or half slide) toward the threat; the back takes the other side (half slide with "man" side and "slide" side).
  - Freq: every dropback.
  - Changes: who is unblocked by design, which is the free rusher the QB must beat with the ball.
- **Protection type by the call.**
  - 5-man (empty or quick): the QB owns the hot.
  - 6-man half slide (most common NFL base drop protection).
  - 7-man: TE stays in (max).
  - 8-man max: two backs and a TE.
  - Gap or area vs BOB/man (big-on-big).
  - Dual-read: the back checks the backer, then releases.
- **Protection check vs a look.**
  - Cue: overload (more rushers to a side than blockers); A-gap mug (double A-gap); a slot or nickel creeping; a walked-up safety.
  - Action: "Magic" or "Man" change (e.g. check to man or BOB when the Mike is head-up on the C so the line can't slide; S24). Switch the slide to the threat side. Swap the TE from route to block ("Tex" or "Y stay"). Check the back to the threat side ("Lion" or "Rex"). Add a chip.
  - Changes: release count (5 to 6 or 7 eligible blockers) and route distribution.
- **Free rusher identification and "hot" ownership.**
  - Who: QB and receivers.
  - Action: tell the hot receiver ("Hot! Hot!") or set "sight adjust" (built into the route). Receivers convert to a quick break when their defender blitzes.
  - Changes: throw timing. The ball must be out before the free rusher arrives.
- **Back's pre-snap aligning ("cheating") and RB checks.**
  - Who: RB.
  - Cue: the linebacker he owns; the blitz side.
  - Action: align on the threat side (offset), check-release (block the blitzer, else release to a route), or swap sides with a QB signal.
- **TE / H-back block-or-release ("check-release", "Bluff").**
  - Who: TE.
  - Cue: the end or overhang's alignment, and whether the edge defender is aligned to rush or drop.
  - Action: stay in vs a wide rusher; release vs a drop.
- **Line calls inside the slide.**
  - Who: OL (C, guards, tackles).
  - Action: "Tom/Ted" or "Gap/Lock" swap with a neighbour vs games; "Fan/Bump" for twists; "Hinge" or "Turn"; "You/Me" exchanges vs stunts; "Lock" (keep blocking your man; no exchange); "Banjo".
  - Cue: a defensive alignment or stance that signals a twist or game (both DL in light stances, the tackle wide, an uncommon depth).
  - Changes: picking up stunts.
- **Snap count and cadence knowledge.** OL all know the count. See 1.8.

### 1.4 Run checks and kill calls

- **Kill (run-to-run or pass-to-run "can").**
  - Who: QB.
  - Cue: box count, the defensive front (e.g. a 3-tech to the call side vs an inside zone), the shading or alignment of a defender (shade nose vs head-up), or a safety drop-down.
  - Action: flip the play ("Kill, kill" runs the second play; flip "Mirror" or "Opposite" for direction); change zone to gap or outside zone to inside zone; change to pass.
  - Freq: [est] common on early downs. Spread college teams with a "look at the sideline" method change about 20-40% of calls **[NCAA; older for many teams post-2024 radio]**.
  - Changes: direction, scheme, run/pass.
- **Run direction "Alert" / "Opposite" / "Strong / Weak".**
  - Who: QB, C or OL.
  - Cue: the number of defenders on each side of the C (count "bubble" side); 3-tech side; where the safety rolled.
  - Action: run to the bubble side (fewer DL, more space) or away from the extra rolled-down defender.
- **OL run-blocking combination calls.**
  - Who: C and guards (C usually sets the "point" for zone).
  - Cue: the DL shades (0/1/2i/3/4i/5/7/9 technique); a stance tell on slant; linebacker depth.
  - Action: "Deuce", "Ace", "Trey", "Tex", "Blue/Ice" combo calls; "Gap", "Down", "Over"; "Fold" for a pull; changing zone track. ID of a "plus-one" or "bubble".
  - Changes: the run-blocking matchups.
- **Option / RPO pre-snap read.**
  - Who: QB.
  - Cue: the conflict defender (overhang, apex, nickel or 5-tech) pre-snap; box count; the "pre-snap" read side.
  - Action: decide which read defender to use (give/keep or throw), or bypass the post-snap read with a pre-snap "now" throw.
  - Changes: run/pass.
- **Unbalanced or tackle-over alert.** Offensive formation into a defensive check. Who: offence; changes defensive strength calls.
- **Short-yardage check (e.g. QB sneak or "tush push" alert).**
  - Who: QB, C.
  - Cue: the A gaps are open or weakly defended.
  - Action: check to a sneak on 3rd/4th-and-1.
  - Note: the NFL debated banning the "tush push" (push from behind) in 2025 (S25).

### 1.5 Audibles to a different play type

- **Audible (full change).**
  - Who: QB, often after a look to the sideline.
  - Cue: a mismatch (a linebacker on a slot, or a DB on a TE); a blitz look; a coverage that beats the call.
  - Action: a new play by code word, wristband number, colour or hand signal.
  - Freq: no public number. [est] Varies hugely; low single-digit % to 20%+ of plays for veteran QBs.
  - Changes: everything.
- **Dummy calls and "dummy audibles."**
  - Who: QB.
  - Action: live vs dead colour or code; "Omaha" (Manning's meaning varied: reset the snap count, or "snap on the next sound"). Fake cadence and fake changes to bait a reveal.
  - Changes: defensive disguise timing. They get the defence to show its true look early.
- **"Can" system **[est]** (Payton, Belichick-era Patriots).** Two plays called; the QB "cans" to the second if the look is wrong.
- **Mismatch hunting.**
  - Who: QB, OC.
  - Cue: a linebacker or safety on a WR; a heavy package defender on a speed back; a backup corner.
  - Action: isolate with motion or formation; throw a fade or quick out to that side; a "matchup" alert.
  - Changes: target selection.
- **Hot-route or route-tag audibles.**
  - Who: QB to one or more receivers.
  - Action: change one route by hand signal (e.g. fist for a slant, tapped helmet for a go), a word ("Hot", a number), or a "Smash" or "Stick" tag. Only one or two players change.
  - Freq: [est] the most common form of in-game adjustment for modern NFL QBs.
- **Protection or play "flip".**
  - Action: mirror the play to the other side (e.g. vs a field corner who is a mismatch).

### 1.6 Motion and shifts (to diagnose and to move defenders)

General:

- **Who:** WRs, TEs, backs; the QB triggers it with a heel click, clap or cadence word.
- **Freq:** about 64% of plays with any shift or motion in 2025; about 22% with motion at the snap in 2023 (S1, S2). NGS classifies 19 motion types, including jet, orbit, fly, glide and exit (S22).
- **Changes:** coverage diagnosis, leverage, blocking angles, run fits, defensive communication load, and the snap-timing cue for the defence.

The motion and shift types, and what each tells or changes:

- **Man-vs-zone diagnosis motion (across the formation, "Zip", "Zoom", "Rip", "Liz", "Return").**
  - Cue: a defender travels with the motion man ("trail" or "run") suggests man. Defenders bump, re-leverage or pass the man off (zone or lock-and-pass, "spin" of the safety) suggests zone.
  - Caveat: modern defences "bump" in man and spin, so it is less reliable than in 2015 (S2, S26).
  - Research: in 2024 Big Data Bowl data, cornerbacks follow (fewer switches) and free safeties switch more. Fewer switches and lower "entropy" of defender assignments point to man. Motion features improve man/zone prediction over pre-motion features (S9).
- **Change-of-strength motion ("trade" TE, "Over", "Flip").**
  - Cue: the defence must re-declare strength; check rotation and linebacker re-alignment.
  - Changes: overload of one side; misaligned defenders; a run lane.
- **Jet / fly / sweep motion (at the snap, full speed).**
  - Changes: horizontally stretches linebackers; holds the backside end. A pitch, sweep or fake action holds defenders (forces the "rock and roll" or lean).
  - Freq: motion at snap is a growing share (S2). San Francisco and Miami are the leading users.
- **Orbit / return motion (behind the QB, then out).** Changes: a misdirection hold on the linebackers and safety; a run fit adjustment.
- **Glide / short motion, "tight" motion to a stack or bunch.**
  - Cue: the defence must decide press or off, and banjo or switch.
  - Changes: free release vs press (a WR in motion can't be jammed at the snap); a pick or rub and a stack release.
- **Exit motion / "empty" motion (RB out to WR).**
  - Cue: who covers the back, a linebacker or a nickel? A linebacker following suggests man (a mismatch); a nickel bump suggests zone.
  - Changes: a 5-wide look forces defensive check-outs (see 2.4).
- **Fake motion / "yo-yo" motion (start and return).** Changes: tests defensive communication; sets up the snap-timing variability that S4 links to less havoc.
- **Shifts (multiple players re-set; "Shift to...").**
  - Changes: the defence must re-check strength, front, coverage and fits; often catches a substitution or an alignment late. Shifts are common on 1st and 2nd down; [est] 10-20% of plays.
- **"Shift and motion" combination ("shift-motion").** The most stressful for defensive communication (S2).
- **Motion to change the box count.** Motion into the box adds a blocker (e.g. a TE "wham" or "slice" motion) and shifts the run-fit numbers.
- **Motion to get a TE or WR "crack" block or to set an edge angle.** Changes: crack-replace rules for the defence ("crack!" call by the corner).
- **Motion as snap-count cue for the defence.** The defence times its rotations and stunts to the motion (S2). The offence counters by varying the snap timing (S4).

### 1.7 Receiver splits, alignment and receiver-level reads

- **Split adjustments (route-tied).**
  - Who: WRs.
  - Rule examples: widen for an in-breaking route, reduce (tight split) for an out, corner or crack block. Inside the numbers vs on the numbers. A minimum distance from the sideline (about 5-6 yds).
  - Defensive tell: a tight split suggests a crack or an out-breaking route; the defence reads this (see 4).
  - Offensive counter: "same split" coaching to hide intent.
- **Release plan pre-snap.**
  - Who: WR.
  - Cue: the corner's press technique (inside or outside shade, hands).
  - Action: pick a release (speed, swim, hesitation); pre-snap stance adjustments.
- **Option-route pre-snap leverage read.**
  - Who: slot or TE.
  - Cue: the defender's leverage and depth and the safety shell.
  - Action: decide the likely break (sit vs zone, away from leverage vs man). Pre-snap info is then confirmed post-snap.
- **Sight adjust / hot read recognition.**
  - Who: WRs, TEs, backs.
  - Cue: their defender walking up to blitz, or the safety over them blitzing.
  - Action: "Sight" route (quick break into the vacated area); eyes to the QB immediately.
  - Changes: quick throw vs a blitz.
- **Stack, bunch and nub formations.** These shape how the defence plays release (press vs banjo/switch). The offence picks them to beat press man.
- **Receivers "looking at the sideline" or checking the call with the QB.** Needed in noisy stadiums (silent count).
- **Covered/uncovered check.** WRs check they are on or off the ball (formation legality). A flag risk.

### 1.8 Cadence, tempo, quick snaps and hard counts

- **Snap count variation.**
  - Who: QB.
  - Action: "first sound" or "on one/two/three"; a "silent count" (the C snaps on a QB leg lift, or on the guard's tap); "freeze" or "dummy" counts.
  - Freq: every play. Silent counts are most used on the road. Gun snaps use a "clap", heel lift or C "look-and-snap".
  - Changes: the defensive jump and get-off; the offence's own false-start risk.
- **Hard count (try to draw offside).**
  - Who: QB.
  - Cue: a DL with a twitchy stance or tendency on film, or a 3rd/4th-and-short.
  - Action: an exaggerated, bobbing loud count, typically on 4th-and-short with no intent to snap. If no defender jumps, take a delay of game or a timeout.
  - Freq: NZI 75 and encroachment 34 in 2025 (S11), about 109 flags over 272 games. That is roughly 0.4 per game, or 0.2 per team-game, plus some defensive offside not counted here. Not all of these come from hard counts.
  - Changes: a free 5 yds or a first down; also a "free play" if a defender is offside and the play goes on.
- **Free play.**
  - Who: QB (and WRs).
  - Cue: a flag or a defender in the neutral zone (offside; the officials let play go).
  - Action: snap immediately and throw deep; nothing to lose.
- **Quick snap / "sugar huddle" / "NASCAR" tempo.**
  - Who: QB, OC.
  - Cue: the defence substituting (a mismatch or 12 men), the defence not set, defensive tired or confused, or after an explosive gain.
  - Action: snap as soon as the officials allow. Rules: in the NFL, if the offence substitutes, the defence must be allowed to substitute (the umpire stands over the ball). No such protection if the offence does not sub.
  - Freq: no-huddle about 10-12% of NFL plays (S10). Much higher in many college offences.
  - Changes: stops defensive substitution and disguise. PFF found 2025 rotation rate fell in regular season partly due to tempo (S6).
- **Hold-and-look tempo ("look at the sideline", "freeze").**
  - Who: offence lines up fast, then the QB and players look to the sideline after the defence declares. The OC sends a new play.
  - **[NCAA; older]** Common 2010s spread offences. Reduced by helmet radios since 2024.
- **Slow-down tempo / milking the clock.** The QB snaps late in the play clock (1-3 s) to burn time when leading. Defences then see longer looks (more disguise time).
- **Snap timing relative to motion.** The QB snaps on variable timing relative to motion (S4). Too predictable gives the defence a "jump" cue (S2).

### 1.9 Personnel and formation into checks (offence's side)

- **Personnel grouping choice.** 11/12/21/13/10/22/empty. Forces the defence to match. Heavy personnel with spread formation ("12 personnel in 2x2") creates a base-vs-nickel conflict.
- **Formation into play choice ("formation check").** The OC calls a family; the formation sets up a known defensive response (e.g. 3x1 forces a check such as Solo or Mable in Quarters). The QB plays off the defensive check.
- **Sub-and-snap / personnel tricks.** Substituting late to catch the defence; a "swinging gate" or "unbalanced" set; sending a player to the sideline at the last moment ("hideout", now illegal in spirit) **[older]**.
- **Formation to reveal the defensive check.** E.g. "nub TE" to test how the defence sets strength; empty to see check-outs; "tackle over" to see if the defence adjusts its strength.

---

## 2. DEFENCE

### 2.1 Defensive play call and strength calls

- **Call delivery.**
  - Who: DC to green-dot player (usually the Mike linebacker or a safety) by radio until 15 s. Then hand signals, wristbands and boards from the sideline (S12, S13).
  - Action: the green-dot player relays front, coverage, pressure and checks in the huddle or with signals.
  - Changes: the base call for the play.
- **Personnel recognition and substitution.**
  - Who: the DC and the sideline "personnel caller" (a coach yells the personnel, e.g. "12! 12!").
  - Action: match the package (base, nickel, dime, big nickel, goal line). Freq: nickel is about two-thirds of snaps or less, base about 24% (S5).
  - Counter: a sub-and-snap tempo; heavy personnel with a spread formation.
- **Strength call ("Strong left / right", "Field / Boundary", "Pass strength / run strength", "Liz/Rip").**
  - Who: Mike or a safety, usually the strong safety or a nickel. In college, the safety or Mike.
  - Cue: the formation (TE side, the number of WRs, field vs boundary by hash). Some defences set by passing strength (most receivers), some by TE (run strength), some by field.
  - Action: sets the front's direction (e.g. "Over" or "Under"), the coverage's rotation side, and which linebacker is where.
  - Changes: run fits and coverage leverage.
  - Note: a "Nub" call (no WR outside the TE) and a "Twins/Trips" call are common sub-checks.
- **Front call.**
  - Who: Mike or DL caller (often a DT).
  - Examples: Over, Under, Odd (Tite or "Mint" 3-4 with 4i's), Bear, Wide 9, Okie, "Mug" (A-gap walk-up).
  - Changes: gap assignments and DL techniques.
- **Coverage call.** The safety or Mike relays (e.g. "Cover 3 Sky", "Quarters", "Cover 1 Robber", "Tampa 2", "Cover 6" [Quarter-Quarter-Half], "Cover 9" [Match 3 for Fangio-family defences]).
- **Run fits.**
  - Who: Mike or safety.
  - Action: assign who has which gap vs the formation: the "fit" call, e.g. "Spill" or "Box" (force vs spill), alley defender, "Plus" (extra box player).
- **Tendencies call ("Watch the screen", "Draw!", "Boot!").**
  - Who: Mike, safeties and DL.
  - Cue: personnel and formation tendencies from film (e.g. a back offset to one side means the run goes the other way); down and distance; this team's tendency in this field zone.
  - Action: alert the rest of the defence.
  - Changes: reaction and anticipation for the play.

### 2.2 Checks vs formation, personnel and motion

- **Coverage check vs 3x1 / trips.**
  - Who: safety (free or strong) or Mike.
  - Cue: three receivers to one side.
  - Action: "Solo", "Mable", "Poach", "Stubbie" (Quarters family; Saban terms), "Skate" (switch coverage on trips; S2), "Special". Changes who has the No. 3 receiver and whether the backside is 2-on-1 or man.
  - Freq: [est] trips is one of the most common NFL formations (roughly 20-30% of snaps).
- **Coverage check vs 2x2 / 2-back / empty / bunch / stack.**
  - Action: man coverage on stacks: banjo, "in-out" or "switch" calls; bunch: "Box" or "Banjo" or "Point".
- **Check vs heavy personnel (12, 21, 13).**
  - Action: Storm Check (Fangio): Cover 2-Roll that disguises coverage while playing the run with heavy personnel (S27). A "Strong Storm 2 Z" lineage from Dick LeBeau.
  - Changes: run fits plus a 2-high disguise.
- **Check vs TE or back alignment changes.**
  - Cue: a TE flexed or detached ("Flex" alert), a back offset (strong or weak) or a fullback.
  - Action: re-set the strength or the run fit.
- **Unbalanced / tackle-over check.**
  - Cue: an eligible tackle or too many linemen to one side.
  - Action: "Unbalanced!" call; shift the front over a gap; re-ID the ends.
- **Formation-into-blitz-check.**
  - Cue: a formation that defeats a called pressure (e.g. empty vs a 5-man pressure that leaves a hot).
  - Action: check out of the pressure or switch the blitz to the other side.
- **Two-back or heavy "run check".** Cue: an I-formation or two-back set suggests a run. Action: add a safety to the box, "check Bear".

### 2.3 Motion adjustments

General:

- **Who:** corners, nickels and safeties chiefly. The Mike and the safety carry the communication.
- **Freq:** faced on about 64% of plays with any motion (S1), and about 22% with motion at snap (S2).
- **Changes:** re-leverage, coverage responsibility and run fit. The defence must re-communicate in under 2 s (S4).

The adjustments:

- **Lock / run / trail (man).**
  - Who: the man defender.
  - Action: follows the motion man across the formation. Exposes man coverage to the QB (S26).
- **Bump / slide (zone or man with a pass-off).**
  - Who: linebackers, nickel or safeties.
  - Action: defenders shift one player over toward the motion, so no single defender crosses the formation. Hides man coverage (a "bump" man variant) (S26).
- **Spin (safety rotation with motion).**
  - Who: the safeties.
  - Action: one safety rotates down to the motion side and the other spins to the middle: a 2-high rotates to 1-high (or reverse).
  - Changes: the coverage shell changes at or after the snap.
- **Rock-and-roll / "Rock" (safety-led rotation as motion goes across).**
  - Who: the safeties.
  - Action: the safeties rotate as the motion crosses (one "rocks" down; the other "rolls" to the middle). It covers the motion man in a 1-high structure.
  - Caveat: coaching terminology differs by staff. Treat lock, bump, spin and rock as generic labels.
- **Switch / "Banjo" on motion (in man).**
  - Who: corner and nickel.
  - Action: exchange assignments as the motion man crosses the other receiver. Avoids losing a defender in the wash (S26).
- **"Push" or "Shift" the front with motion.**
  - Who: DL and linebackers.
  - Action: move the front strength with the motion, e.g. if the TE motions, the front flips "Over" to "Under".
  - Changes: run-fit gaps.
- **Jet or orbit motion responses ("Jet!" or "Orbit!" alert).**
  - Who: Mike, overhang and backside end.
  - Action: assign a defender to the jet sweep (e.g. the backside end "stays home" for reverse or boot; a "rock" safety for the sweep side). Linebackers do not over-pursue ("Eyes!").
- **Motion as a timing cue for the defence.**
  - Who: everyone, especially pressure players.
  - Action: time rotations, blitzes and stunts to the motion. Motion at the snap tells the defence when the ball is coming (S2). Spagnuolo (KC) and Macdonald (BAL) are named exponents.
  - Changes: better get-off and disguise vs motion. BAL was 1st in EPA per play allowed on motion plays (2023) (S2).
- **Crack / "Crack!" alert.**
  - Who: corner, safety or overhang.
  - Cue: a WR in a tight split or motioning inside the tackle box.
  - Action: corner replaces the force ("crack-replace"); a safety becomes the alley player.
- **Motion check-outs.** Motion to empty or into a bunch forces a coverage check (see 2.4).

### 2.4 Pressure calls, blitz checks and check-outs

- **Pressure call.** Who: DC via the green dot. Five-man pressure, "zone blitz" (fire zone), Cover 0 or Cover 1 man blitz, creeper or simulated pressure.
- **Simulated pressure / creeper.**
  - Action: show 5+ rushers, rush 4 with a dropper (a DL or edge drops; a DB rushes) (S28). The Eagles led simulated pressure in 2025 (S8); Macdonald's Ravens popularised them (S2).
  - Changes: the QB's protection ID and hot read.
- **Blitz check-outs vs empty.**
  - Who: Mike or a safety.
  - Cue: empty (5 eligible spread out) or 4 WRs with a back flexed.
  - Action: "Check-out" or "Check" to a 4-man zone rush; or keep the pressure only if the rush is sure; switch the dropper so no hot throw is open.
  - Changes: the rush count and coverage. Empty is a common offensive answer to pressure.
- **Blitz check by formation ("Smoke"/"Fire" side).**
  - Action: blitz to the field or boundary, strong or weak, depending on formation and where the back lines up (the back's side gets the "dog").
- **Blitz "check-with-me" (the Mike calls the pressure at the line).**
  - Who: Mike or a safety.
  - Cue: protection tells (back side, OL stance, the C's point).
  - Action: move the blitz away from the RB side or to the slide-away side.
- **Pressure disguise ("sugar" or "mug" A-gaps, walk-up looks).**
  - Who: linebackers, safeties.
  - Action: walk up then bail; show double-A-gap then drop; "creep" late in the play clock. Timing tied to the cadence or the motion.
- **Re-mug / "dummy" pressure after the offence checks.** Changes: neutralises the QB's protection change.
- **Pressure abort vs hard count or late check ("Peel" or "Bail").** Who: blitzers. Cue: the offence changes the protection. Action: drop out of pressure and play the coverage.

### 2.5 Stunts and DL calls

- **DL game / stunt call.**
  - Who: DL caller (often a DT or the edge).
  - Examples: "Tex" (tackle-end), "Ex" or "Exit", "Pirate" (all DL slant), "Twist", "Loop", "Pick", "Ram" (DT crosses), "Nasty"/"Eagle".
  - Cue: the OL's stance and set (wide splits or a "sitting" tackle); a pass-down situation; the protection's slide direction (stunt into the slide or away).
  - Changes: a mismatched protection or an open lane.
- **Slant / angle call ("Slant Strong", "Angle Weak").**
  - Who: DL.
  - Cue: the run tendency to a side or the formation.
  - Changes: gap shift at the snap; a counter to a zone blocking track.
- **DL alignment adjustments.**
  - Who: DL.
  - Cue: the OL split (a wide split suggests a pass or a gap scheme; a tight split suggests an outside zone); the TE alignment (on/off the ball, wing); the back's offset; the guard's stance.
  - Action: tighten or widen the technique (e.g. 5-tech to 4i; "Load" or "Reduce" calls; "Pinch").
- **Pass rush plan pre-snap.**
  - Who: edge and DT.
  - Cue: the OT's set (vertical vs jump set tendencies); the TE chip; the back offset.
  - Action: pick a move; "rush lane" discipline (contain on a mobile QB: "Rush Lane! Contain!").
- **Get-off timing.**
  - Who: DL.
  - Cue: the ball (a "key the ball" rule), the OL's movement, the C's hand or head, cadence patterns from film.
  - Changes: jump advantage. A risk of offside or NZI.

### 2.6 Disguise and rotation

- **Pre-snap shell disguise.**
  - Who: safeties, corners.
  - Action: show 2-high and rotate to 1-high (or reverse); show press and bail at the snap; show Cover 2 and play Quarters.
  - Freq: about 30% of snaps (S5). Safety rotation 30.2% (2025) (S6). Team extremes: PHI 87% two-high disguise rate; LAR 27% (S29). Coverage Tendency Difference (pre-snap vs post-snap) average 19.8%: CHI 37.3%, MIA 6.5% (2025) (S6).
  - Timing: tied to the motion, the cadence or "creep" late in the play clock. Tempo reduces it (S6).
  - Changes: the QB's pre-snap read is wrong and the post-snap read is delayed.
- **NGS disguise definition.** "Split-safety zone pre-snap to single-high man" plus the "spin to Cover 0" (S22). NGS also models the "pre-snap coverage" the QB sees (S22). The Big Data Bowl 2025 winning model compared pre-snap predicted coverage vs actual (S9, S30).
- **Corner disguise.** Press-bail, "cloud" corner vs "soft" corner; corners alternate leverage to confuse the WR's release and the QB's read.
- **Linebacker and DL disguise.** Mug and bail; walk-up at the line and drop out; show a 4-man front from an odd front (and the reverse).
- **"Simulated" coverage and late communication.** The defence gives fake calls in an audible voice; the offence decodes defensive calls; the defence uses "dummy" words. The Chiefs and Ravens are the paradigm (S2).
- **Post-snap "MOFO-to-MOFC" vs "MOFC-to-MOFO."** These are what the QB has to re-read after the snap. In the sim's terms this is where pre-snap expectation diverges from post-snap reality.

### 2.7 Alignment and leverage checks (individual defenders)

- **Corner leverage call.**
  - Who: corner and safety.
  - Cue: the WR's split (tight vs wide), the route tendency, the safety help location.
  - Action: inside or outside leverage, press or off.
- **Nickel/apex alignment.** Apex between the slot and the box; walled in the slot's face; or "on the line". Alignment depends on run vs pass threat.
- **Overhang defender.** "Conflict" player; moves to the apex vs a pass formation or into the box vs a run look.
- **Safety depth and width check.** Re-check depth after shifts; move toward the passing strength.
- **"Spill" vs "squeeze" (kickout / wrap) assignment confirmation.** Who: linebackers and edges.
- **"Read" keys.**
  - Who: linebackers.
  - Cue: the guards' stance, the back's alignment or the QB's depth; the OL's weight (light or heavy hands).
  - Action: pre-snap "keys" set the linebacker's first step.

### 2.8 Communicating offensive tendencies (from film)

- **Formation and personnel tendency alerts.** "21 Strong I, watch the toss" etc. Who: Mike and safety.
- **Back alignment tells.**
  - Cue: back depth (deep suggests a run; shallow or offset suggests a pass or protection); offset side (run away from the offset in many zone teams; pass protection to the offset).
  - Action: alert the run-direction tendency.
- **QB tells.**
  - Cue: the QB looks at a pre-snap read; he points or IDs the Mike; his foot set or hand position; a "fake" vs real check.
  - Action: the Mike alerts to the RPO, screen or blitz pick-up.
- **OL tells.** See 4.
- **Down-and-distance and field-zone tendencies.** E.g. this team runs "Y-cross" on 3rd-and-medium. The Mike calls a "pass" alert. Freq: every play.
- **Situational calls.** "Two-minute" alerts; "Pass/Draw"; "Screen"; "Swinging gate"; "Fake" alerts on 4th down.

### 2.9 Substitution matching and game-day packages

- **Matching personnel.** Every substitution, including late swaps. Counter: tempo (S6).
- **Sub-package specialists.** A dime linebacker, a pass-rush "NASCAR" package (four edges), a goal-line package, a "big nickel" (S as the 5th DB).
- **Too many / too few men.** The defence must count: "Count 11!" call by the Mike. Penalty and timeout risks.
- **Fatigue response.** The defence cannot sub vs no-huddle (NFL rule: if the offence doesn't sub, the defence isn't granted time). Pre-snap read: the tempo forces simpler calls ("Tempo call"). College teams use "Tempo" call sets **[NCAA]**.

---

## 3. SPECIAL TEAMS

### 3.1 Punt (punting team)

- **Protection call.**
  - Who: the personal protector (PP, the up-back).
  - Cue: the rush look (how many rushers, overload).
  - Action: "Right" or "Left" shift of the slide; ID the extra rusher; "Peel" or "Hold" call.
  - Freq: every punt (3.5 punts per team-game in 2025; S17).
- **Fake check ("Check, check" or "Alert").**
  - Who: PP or punter, with the sideline green light.
  - Cue: an uncovered gunner or a vise not set (one gunner single-covered); the rushers dropping out ("safe" look); a box or "punt safe" look.
  - Action: run a pre-planned fake (direct snap to PP, a pass to the gunner) only if the look is there. Otherwise kill it ("Kill" call).
  - Freq: fakes under 1% of punts; fake runs on 4th-and-3 or shorter convert 68-75% (S16).
- **Gunner split and release.**
  - Who: gunners.
  - Cue: a vise (double coverage) or a single jam.
  - Action: adjust split (tight vs wide) and release.
- **Directional punt call.** Who: punter and PP. Cue: the returner alignment, the wind, the field. Action: punt the ball to a sideline or kick it "away" from the returner.
- **Pooch / "plus-territory" check.** Inside the opponent's 40-50: "Pooch" punt or a "rugby" style call.
- **Pre-snap snap timing.** The long snapper picks his snap once the punter is ready; there is a "check timing" to draw an offside or to beat the play clock.

### 3.2 Punt return (receiving team)

- **Return or "Safe" call.**
  - Who: ST coordinator via signal; the returner side.
  - Cue: down and distance (4th-and-short: "Punt Safe", keep defence on the field; or the "hold-up" call).
  - Action: "Return Right/Left" (wall), "Hold-up" (block gunners), "Block" (max rush), "Safe" (fake alert, regular defence personnel).
- **Fake alert ("Fake! Fake!").**
  - Who: the "fake-watch" or "check" player (often a linebacker on the line).
  - Cue: a shifted formation, the PP standing up or moving, the punter's depth, a direct-snap look.
  - Action: change from return to defence.
- **Vise call on gunners.** Who: the ST coordinator, by the gunner's speed and split. Action: double (vise) the dangerous gunner.
- **Returner decision pre-snap.** Who: returner. Cue: the wind, the punter's tendency, the field position. Action: set depth, fair-catch plan, "Peter" (stay away inside the 10) call.

### 3.3 Field goal and PAT

- **Fake check (FG fake).**
  - Who: holder or kicker.
  - Cue: the defence's alignment, e.g. an unblocked edge, or a single player outside who is "sleeping".
  - Action: a "check" call that runs the fake only if the look is there.
- **FG block call.**
  - Who: the FG block unit.
  - Cue: the snap timing, the OL's splits, the kicker's operation time (about 1.3 s target), the wing's alignment.
  - Action: "Block Right/Left/Middle", "Overload"; leaping over the line (illegal, NFL); "jump" the snap count with timing.
- **Fake alert (defence).** "Fake!" call by the defenders watching the holder's hands, the kicker's approach, or a lineman or wing leaving early.
- **2-point vs PAT decision.** Sideline, often a pre-set chart.

### 3.4 Kickoff and kick return

- **Kickoff (NFL dynamic kickoff, 2024+).**
  - Structure: setup and landing-zone rules (S14).
  - Onside: since 2025 the **trailing team may declare onside at any time**. Before 2025 it was 4th quarter only (S14). Under the dynamic kickoff, no surprise onside exists (they must be declared). Recovery rate about 5-6% (S15).
  - Return rate rose from 32.8% (2024) to 74.5% (2025) after the touchback moved to the 35 (S15).
- **Onside alert [NCAA / NFL surprise rules].**
  - Who: the "hands team" and front-line players.
  - Cue: the kicker's approach angle or position, the kicking-team alignment (overload).
  - Action: "Onside!" alert; the front line watches the ball.
  - In college, surprise onside remains possible with traditional kickoff rules.
- **Return call.**
  - Who: the ST coordinator.
  - Action: return direction (middle, right, left, reverse); "Squib" alert; fair-catch on kickoffs in college (fair catch inside the 25 as touchback, **[NCAA]**).
- **Kick direction.** The kicker places the kick to a side to avoid a returner or to pin. Pre-snap read: the receiving team's alignment.

### 3.5 Special-teams sideline and personnel

- **Unit count and substitution.** "Count 11!"; illegal participation; "Wedge" check.
- **Fair catch and "Poison" rule.** Returners pre-plan the "Poison" call (stay away from the bouncing ball).
- **Swinging gate and trick formations.** On PATs and FGs, the offence shows an unusual formation; the defence must check alignment and numbers.

---

## 4. TELLS PLAYERS READ

These are the cues behind many of the reads above. In a sim, they are tells that a high-IQ or film-studied player could exploit, and that a disciplined player could hide.

### 4.1 Offensive tells (read by the defence)

- **OL stance and weight.**
  - Heavy hand (weight forward, knuckles white) suggests a run, especially a drive or gap scheme.
  - Light hand or sitting back suggests a pass.
  - Staggered stance (inside foot back) suggests a pull or a pass set.
  - Hips cocked or the head turned suggests the direction of the play (e.g. a guard pulling).
- **OL splits.** Wider splits suggest a pass or a gap or draw scheme (to create lanes). Tighter splits suggest a zone run (especially an outside zone) or a short-yardage play.
- **Guard looking.** A guard looks at the linebacker he will "climb" to; a tackle peeks outside at the rusher he must block.
- **C's head or hand movement.** The C adjusts the ball before snapping; some leak the snap by changing grip or by lifting their head. DL key the ball.
- **QB tells.** His eyes (staring at a receiver); stance depth in the gun (deeper on pass); pointing; foot set; the hand clap.
- **RB tells.**
  - Depth: deep (about 7 yds) suggests a downhill run; a "pistol" or shallow suggests a pass or zone run.
  - Offset: in zone teams the run often goes away; in protection the back aligns to the blitz side.
  - Weight on the fingertips or leaning: suggests a run direction.
  - Eyes on a linebacker: suggests a protection assignment.
- **WR tells.**
  - Splits: tight for a crack block, an out-breaking route or a stack; wide for an in-breaking route or a go.
  - Stance: a lazy or relaxed stance suggests a run (no route); "looking in" at the QB suggests a quick throw.
  - Leaning or looking at a defender they intend to crack.
- **TE tells.** Hand in the dirt vs two-point stance (pass); a flex or detached alignment (a pass); weight forward (a block).
- **Formation and personnel tendency.** A specific personnel with a specific formation can be 80%+ run or pass on film for a given opponent [est].
- **Motion type tells.** Jet motion with a specific back alignment means a jet sweep or fake. Return motion suggests misdirection.
- **Cadence tells.** The QB's cadence rhythm; the count he snaps on most often; the "clap" before the snap.

### 4.2 Defensive tells (read by the offence)

- **Safety depth and width.** Depth at 8-10 yds suggests rotating down or a robber; on the hash and at 12-15 suggests 2-high zone; creeping late suggests a blitz or a rotation.
- **Safety feet and hips.** Squared up vs angled (a tilt toward a side suggests rotation to that side).
- **Corner eyes.** Eyes on the QB suggest zone; eyes on the WR suggest man.
- **Corner leverage and depth.** Inside leverage, press suggests man with help over the top. Off with outside leverage suggests Cover 3 or Cover 2 (Cover 2: the corner is squatting at 5-7 yds, outside leverage).
- **Linebacker depth and position.** Walk-up into a gap suggests a blitz; depth suggests a drop. A linebacker "creeping" with the cadence suggests a pressure.
- **DL stance.** Heavy front-hand weight suggests a slant or a run fit; lightness or a wider stance suggests a pass rush; a "cheated" stance (angled) suggests a stunt or slant.
- **DL alignment shifts.** A 4i moving to a 3-tech suggests a stunt or slant; a nose shading suggests an A-gap pressure.
- **"Tell" by the Mike linebacker's calls.** The offence can decode words or hand signals; the defence uses dummy calls.
- **Substitution tells.** Dime personnel suggests a pass rush or a pressure; base personnel suggests a run fit.
- **Time on the play clock.** Disguise "creep" tends to start at about 5-7 s on the play clock or with the QB's cadence.

---

## 5. GAME MANAGEMENT AND SIDELINE

- **Play clock management.**
  - Rules: NFL 40 s (25 s after some stoppages); NCAA 40/25 s (S31).
  - Who: QB, C (and the sideline).
  - Action: snap early to deny disguise (tempo), or late to burn clock and hide checks. A "clock" call to snap fast when at risk.
  - Delay of game: a frequent result of a late check or a communication failure.
- **Timeouts to avoid a bad look.**
  - Who: QB or HC.
  - Cue: a defensive look that defeats the call (e.g. a pressure on 3rd or 4th down that the call can't handle); or a substitution issue (12 men, a mismatch).
  - Action: call a timeout before the play clock expires.
  - Freq: [est] a significant share of first-half timeouts are "look" timeouts rather than clock timeouts.
  - Changes: lets the offence (or defence) re-call the play; it costs a timeout.
- **"Icing" the kicker.** A defensive timeout right before a FG snap. Its effect is disputed.
- **Sideline signals and communication limits.**
  - Radio cutoff at 15 s: one green-dot player per side. In NFL the QB and one defender (S12). FBS college since 2024 (S13).
  - After the cutoff: hand signals, wristband numbers, boards, sideline gestures (e.g. "Hurry!").
  - Signal stealing: a known risk. It drove college to adopt radios (S13).
  - Tablets: in NFL and (since 2024) in FBS college, video-only on the sideline. No analytics on the tablets in college (S13).
- **Down-and-distance and 4th-down decisions.** Pre-snap 4th-down "go" decisions, aided by analytics. The offence lines up to go and may use a hard count (see 1.8). The defence decides whether to call a timeout or a "Hold" call.
- **Two-minute and four-minute modes.** The offence uses a "Freeze" call or a "Spike" call (clock stop by spike, which is a pre-snap decision). The QB may audible at the line using a "two-minute" call sheet.
- **Challenge and replay timing.** A coach must challenge before the next snap. The offence's tempo can deny a challenge.
- **Injury timeouts and "faked" injuries.** **[older / disputed]** used to slow a tempo offence. Rules penalise them in some cases.
- **12 men / substitution confusion.** Who: the officials and the sideline. Changes: free plays for the offence ("12 men on the field", a quick snap to catch the defence).

---

## 6. HOW FILM STUDY FEEDS PRE-SNAP READS

- **Self-scout and opponent scout.**
  - Who: coaching staff, QB and defensive leaders.
  - Action: break down the opponent's tendencies by down and distance, personnel, formation, field zone and motion.
  - Changes: the call sheet and the "alerts" for players.
- **Tendency breakdowns.** Run/pass by formation; blitz by down and distance; coverage by personnel. They feed the pre-snap "alert" calls (2.8).
- **Tell catalogues.** Lists of individual tells (e.g. "the RG's heel goes up on pass"). They turn into player-specific reads.
- **Snap-count and cadence studies.** The defence studies the QB's cadence to get a jump. The offence varies it to defeat this (S4).
- **Disguise patterns.** The offence studies when and how the defence rotates or disguises (e.g. "rotates when the motion crosses the formation"). This is now aided by tracking data at NFL level (S22, S30).
- **In-game adjustments.** Sideline tablets show still or video images of the last play (S13). The defence and offence re-check alignments and calls between series.
- **Tracking-based tools.** NFL clubs and Next Gen Stats: pre-snap coverage prediction, disguise detection, motion-type classification (S22, S30).

---

## 7. GAP CHECKLIST FOR THE SIM (things most often missing)

A quick audit list, roughly ordered by how much each would add to realism. Items marked **(high)** carry a measurable effect in public data.

1. **Motion and shift frequency and type** (high). About 64% of plays have motion or a shift; about 22% have motion at the snap. Jet, orbit, fly, glide and exit types (S1, S2, S22).
2. **Defence's motion response** (high). Lock vs bump vs spin; man identification by the QB; more completions with motion (S1, S9).
3. **Coverage disguise and rotation** (high). About 30% of snaps; two-high pre-snap now about 63% of passes (S5, S6, S7).
4. **Protection ID and slide** (high). Mike point, slide direction, free rusher and hot or sight throw.
5. **Box count and run/pass kills** (medium). Light box gives a run; loaded box gives a pass; RPO pre-snap reads.
6. **Blitz show vs actual** (high). Simulated pressures; check-outs vs empty; pressure rate on blitzes about 42% (S8).
7. **Snap timing and cadence** (medium). Hard counts, quick snaps, and timing variance after motion (S4, S11).
8. **Tempo** (medium). No-huddle about 10-12%; limits defensive substitution and rotation (S6, S10).
9. **Personnel matching** (medium). Base, nickel and dime; sub-and-snap.
10. **Communication limits** (low-medium). 15 s radio cutoff; one green-dot player; signal codes.
11. **Special-teams fake reads and onside rules** (low). Fakes under 1%; declared onside (NFL) (S14, S16).
12. **Tells and film study** (low-medium). Stance, splits, depth and eyes as readable cues; a player's IQ or awareness governs reading them and disguising one's own.

---

## Sources

Fetched or confirmed in this session (2026-12-02) unless marked otherwise.

- **S1.** PFF, "Pre-snap motion usage reaches new highs across the NFL". https://www.pff.com/news/nfl-pre-snap-motion-usage-reaches-new-highs-across-the-nfl
- **S2.** The Ringer, "Chiefs-Ravens: Spagnuolo, Macdonald and defending motion" (Jan 2024; cites Seth Walder, ESPN Stats & Info, motion-at-snap 4% in 2017 vs 22% in 2023). https://www.theringer.com/nfl/2024/1/25/24050457/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion
- **S3.** ESPN, "What NFL teams can learn from the Chiefs and 49ers" (motion at snap usage, MIA and PHI 2023 extremes). https://africa.espn.com/nfl/story/_/id/40271635/what-nfl-teams-learn-chiefs-49ers ; also The 33rd Team, https://www.the33rdteam.com/?p=69898 (search snippet only)
- **S4.** "A multilevel model with heterogeneous variances for snap timing in the National Football League" (arXiv 2502.16313; Big Data Bowl 2025 data, 2022 weeks 1-9). https://arxiv.org/html/2502.16313v1
- **S5.** Cody Alexander, MatchQuarters, "Storm Check: Vic Fangio..." (disguise about 30%, closed-post 55-60%, nickel and base shares). https://www.matchquarters.com/p/storm-check-vic-fangio-buccaneers-rams-cardinals-nfl
- **S6.** PFF, "NFL Preseason 2026: Do NFL defenses really show their hand?" (2025 rotation 30.2%, Coverage Tendency Difference, CHI Cover 0). https://www.pff.com/news/nfl-preseason-2026-do-nfl-defenses-really-show-their-hand
- **S7.** NFL Next Gen Stats via NFL.com and NFL Football Operations (two-high 44% in 2019 to 63% in 2024; all teams over 30% in 2025). Seen as search snippets; the NFL Ops page returned 404 when fetched. https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024 ; https://www.nfl.com/_amp/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm
- **S8.** PFF blitz articles: "5 most effective blitzers from the 2025 NFL season" and "Introducing Unlocked Pressure Rate". Search snippets only (blitz about 33%; pressure rate on blitzes 42.3%; PHI simulated pressure leader). https://www.pff.com/news/nfl-5-most-effective-blitzers-from-the-2025-nfl-season ; https://pff.com/news/nfl-unlocked-pressure-rate-week-6
- **S9.** "Integrating Unsupervised and Supervised Learning for the Prediction of Defensive Schemes in American football" (arXiv 2602.10784; BDB 2025 data, 2024 weeks 1-9; man 25% / zone 75% on motion plays; HMM defender-switch features). https://arxiv.org/html/2602.10784v1
- **S10.** PFF, "Fantasy football: NFL pace & volume - how no-huddle trends shape 2026 value" (no-huddle 12.06% in 2024, 9.91% in 2025). Paywalled; figures from the search snippet only. https://www.pff.com/news/fantasy-football-nfl-pace-volume-how-no-huddle-trends-shape-2026-value
- **S11.** Pro-Football-Reference, penalty totals 2018, 2024, 2025. Search snippets; the site blocked fetching. https://www.pro-football-reference.com/years/2025/penalties.htm
- **S12.** NFL.com, "NCAA approves coach-to-player helmet communication for 2024 football season" (NFL QB radio since 1994; defence since 2008). https://amp.nfl.com/news/ncaa-approves-coach-to-player-helmet-communication-for-2024-football-season
- **S13.** NCAA, "Technology rules approved in football" (April 2024: green dot, 15 s cutoff, 18 video-only tablets); CBS Sports on signal-stealing context. https://www.ncaa.org/news/2024/4/19/media-center-technology-rules-approved-in-football.aspx ; https://www.cbssports.com/college-football/news/helmet-comms-is-a-start-but-critics-say-more-steps-needed-to-stop-sign-stealing-in-college-football
- **S14.** NFL Football Operations, "Dynamic Kickoff Rule Explainer"; NFL.com, "Looking at tweak to kickoff, other rules changes for 2025 season". https://operations.nfl.com/updates/football-ops/new-nfl-kickoff-rule/ ; https://www.nfl.com/news/looking-at-tweak-to-kickoff-other-rules-changes-for-2025-season
- **S15.** NBC Sports / PFT, "NFL had 74.5 percent of kickoffs returned in 2025..."; NFL.com, "NFL sees surge in returns with new dynamic kickoff; onside kicks remain concern"; CBS Sports on onside recovery. https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/nfl-had-74-5-percent-of-kickoffs-returned-in-2025-after-only-32-8-percent-in-2024 ; https://www.nfl.com/news/nfl-sees-surge-in-returns-with-new-dynamic-kickoff-onside-kicks-remain-concern
- **S16.** Towards Data Science, "Run more trick plays" (play-by-play study: 177 fakes of about 22,000 punts; fake-run conversion on short 4th downs). https://towardsdatascience.com/run-more-trick-plays-d7c4ff0cd813
- **S17.** NBC Sports / PFT, "Punts are at an all-time low, with NFL teams averaging 3.5 punts per game"; Fox Sports on record-low punts in 2025. https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/punts-are-at-an-all-time-low-with-nfl-teams-averaging-3-5-punts-per-game
- **S18.** PFF, "What the NFL's opening play from scrimmage reveals about offensive philosophy" (under centre 31.9% over five seasons; RPO decline). Search snippet. https://www.pff.com/news/what-the-nfls-opening-play-from-scrimmage-reveals-about-offensive-philosophy
- **S19.** TSN / ABC7, "Why NFL offences are going under center more often in 2026". https://www.tsn.ca/nfl/article/why-nfl-offences-are-going-under-center-more-often-in-2026-n1-49956804/
- **S20.** Audible frequency: no public league-wide figure found. Descriptions only: Bleacher Report, "Highlighting audible usage by the NFL's best QBs" (2012) **[older]**, https://bleacherreport.com/articles/1285529-highlighting-audible-usage-by-the-nfls-best-qbs ; Dummies, "How quarterbacks call plays and audibilize", https://www.dummies.com/article/how-quarterbacks-call-plays-and-audibilize-during-football-games-186846
- **S21.** Fox Sports, "The 25 most important seconds in football: what QBs and coaches say over the headset". https://www.foxsports.com/stories/nfl/25-most-important-seconds-football-what-qbs-coaches-say-over-headset
- **S22.** NFL.com, "Next Gen Stats: new advanced metrics you need to know for the 2025 NFL season" (disguise definition incl. spin to Cover 0; pre-snap coverage model; 19 motion types). https://www.nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season
- **S23.** MGoBlog, "Hokepoints PSA: Always MIKE Before You Hike". https://mgoblog.com/comment/2621574
- **S24.** Protection and Mike-ID coaching sources (search snippets): USA Football, "Inside Jared Hottle's Mike Point system", https://blogs.usafootball.com/blog/3939/inside-jared-hottle-s-mike-point-system ; Football Nation USA, "Why quarterbacks point at the Mike linebacker", https://www.footballnationusa.com/post/why-quarterbacks-point-mike-linebacker ; X&O Labs, "Identifying and blocking pressure in 6-man protection schemes", https://www.xandolabs.com/?p=82241 ; Glazier Clinics, Luke Meadows, "'Magic' man blocking adjustment", https://glazierclinics.com/football-coach-resources/pocket-protection-perfected-magic-man-blocking-adjustment ; Jason Mohns, "The Pass Pro Manual" (half slide, full slide, rip/liz pressure check), https://sendfox.com/jasonmohnsoffense/c/824pnr/featured-course-of-the-day-the-pass-pro-manual
- **S25.** ESPN, "NFL rules changes: tush push, chain gang, kickoffs, celebrations" (2025). https://africa.espn.com/nfl/story/_/id/46088927/nfl-rules-changes-tush-push-chain-gang-kickoffs-celebrations
- **S26.** Jon Svec (Substack), "Adjusting to Motion in Man Coverage" (lock vs switch against cross-formation motion). Search snippet. https://jonsvec.substack.com/p/adjusting-to-motion-in-man-coverage
- **S27.** Same as S5 (Storm Check; LeBeau "Strong Storm 2 Z" lineage).
- **S28.** Cody Alexander, MatchQuarters, "Early-down run pressures / simulated blitz thresholds" (simulated pressure = shows 5+, rushes 4). Search snippet. https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots
- **S29.** MatchQuarters, "Fangio Cover 9: Eagles two-high disguise" (PHI 87% two-high disguise) and "Rams closed-to-open Cover 2 traps" (LAR 27%). Paywalled; search snippets, dates unclear. https://www.matchquarters.com/p/fangio-cover-9-eagles-two-high-disguise ; https://www.matchquarters.com/p/rams-closed-to-open-cover-2-traps
- **S30.** SumerSports / NFL Big Data Bowl 2025 (pre-snap theme; the winning disguised-coverage model by Bajaj and Sandwar). https://www.kaggle.com/competitions/nfl-big-data-bowl-2025/overview ; https://sumersports.com/the-zone/sumersports-big-data-bowl-2026 ; AWS M&E blog, "NFL Next Gen Stats and AWS decode defense coverage patterns", https://aws.amazon.com/blogs/media/nfl-next-gen-stats-and-aws-decode-defense-coverage-patterns
- **S31.** NFL rulebook (play clock; set and motion rules 7-4). https://operations.nfl.com/the-rules/nfl-rulebook/index.html ; NFL.com, "2025 rulebook part 2" (false start 7-4-2, encroachment 7-4-3, NZI 7-4-4), https://www.nfl.com/news/2025-rulebook-part-2

**Background reading (not fetched this session; standard references for the vocabulary used above):**

- Chris B. Brown, *The Essential Smart Football* (2012) and *The Art of Smart Football* (2015), plus the Smart Football blog: pre-snap reads, the Air Raid, Quarters, RPOs.
- Cody Alexander, *Simplifying the Spread* / *Match Quarters* books and the MatchQuarters Substack: defensive checks (Solo, Mable, Poach, Skate), motion responses.
- Bill Walsh, *Finding the Winning Edge* (1997) **[older]**: the protection, audible and game-management chapters.
- Nick Saban / Kirby Smart Quarters and Rip/Liz Match clinic notes (widely circulated): trips checks, strength calls.
- Ted Nguyen (The Athletic / The 33rd Team), Brett Kollmann, Mark Schofield, Matt Bowen, and JT O'Sullivan (The QB School) film breakdowns: QB shell reads, disguise, protection ID.
