# Rules part A: fouls — research for bible [Proposed]
Researched 2026-12-11. Part A of 2 (split for size; part B is 15b-enforcement-overtime-replay.md). Counts: Pre-snap fouls 11 · Passing-play fouls 11 · Personal fouls and conduct 11 · Blocking fouls 9 · Kicking-play fouls 10 · Clock and game-management fouls 3 · Nonstandard game names 1 note · Uncertain 8 notes.

Game match: the game's 60 fouls (rules/classic-pro.json:182-247) were not printed. Only `false_start`, `hip_drop_tackle` and `clock_manipulation` are known by exact string. The assignment also names offside, offensive holding, defensive holding, illegal contact, DPI, OPI, intentional grounding, block in the back and holding on returns as fouls on the game list, so those entries say "named in game list, exact string not printed". Every other foul says "game list not printed — needs a re-read". The enforcement, overtime, replay, coin toss and runoff member names were printed and are matched exactly.

Notes on sources: every URL below was fetched and read for this file. The NFL baseline is the 2025 penalty summary tables on NFL.com (yardage plus rule numbers for every foul, and the NFL foul-code table), the 2026 rulebook landing page and 2026 rulebook PDF on operations.nfl.com, the 2024 NFL rulebook PDF (only Rules 1–5 could be read: periods, coin toss, clock, timeouts, play clock, runoff, substitution, definitions), and the NFL Video Rulebook pages for single fouls. NCAA and high-school differences come mainly from Wikipedia's "Penalty (gridiron football)" table, which compares NFL, NCAA, NFHS and CFL side by side. The NFL rulebook PDFs cut off after Rule 5 when fetched, so NFL Rules 12, 14, 15 and 16 text was never read directly. For those, the file uses the NFL.com penalty tables, Video Rulebook pages, ESPN, NBC Sports (PFT), Fox Sports and Wikipedia. The "three-and-one" and "end of kick" enforcement entries lean on two high-school officiating sources (a Louisiana HSAA PDF and an SCFOA training deck); NFL and NCAA use the same idea in their own words, but no NFL or NCAA page read spelled it out. This is flagged in each entry. The web-search budget ran out partway through, so a few gaps could not be chased (see Uncertain).

Second pass (2026-12-11): the rulebook PDFs (2014, 2023, 2024, 2026) were tried again; the fetcher stops every one at 120,000 characters, which ends inside Rule 5, and the full 2026 PDF host is not reachable from this environment's shell. Operations.nfl.com has no per-rule HTML pages (its rulebook pages list Rule 12–16 section titles with no text). So the second pass read the rule text where the NFL publishes it in HTML: the 2026 rulebook page's penalty tables (rule number for every foul) at https://operations.nfl.com/the-rules/nfl-rulebook/index.html, and the NFL Video Rulebook pages, which quote single articles of Rule 12 (illegal block above the waist 12-1-3(b), peel back 12-2-2, low block 12-2-4, defenseless player 12-2-9, hip-drop 12-2-18, unsportsmanlike conduct 12-3-1). NFL.com's list of health-and-safety rule changes since 2002 gives adoption years. On the NCAA side it read the 2026 NCAA Football Rules and Interpretations book (only Rules 1–2 fit in a fetch: definitions incl. below-the-waist, tackle box, defenseless player), the NCAA's 2026 rule-changes PDF, and the San Diego County Football Officials Association's NCAA rule pages (9-1-6, 9-3-4), which reproduce single NCAA rules. Entries changed in this pass end in "(filled 2026-12-11)".

Key to yardage: AFD = automatic first down; LOD = loss of down; DQ = disqualification. "NFL" is the default; NCAA differences follow.

---

## Pre-snap fouls

### False start [Proposed — In game: "false_start"]
- Aliases: illegal procedure (CFL), FST (NFL foul code)
- Definition: An offensive player who has set moves in a way that simulates the snap. The play is blown dead at once.
- Components: Any quick, abrupt movement by an offensive player, or an interior lineman moving after taking his stance. NFL rule 7-4-2. Five yards. A related NFL 5-yard foul is the illegal snap (7-6-3, 7-6-4).
- Purpose / weak against: Protects the defense from being drawn offside by fake snaps. Hard counts try to draw the defense instead. Loud crowds raise false starts on the road. NCAA and high school: also 5 yards.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2, https://www.dummies.com/sports/football/common-penalties-in-american-football/
- In game: `false_start` (exact match)

### Offside (defensive) [Proposed — In game: named in game list, exact string not printed]
- Aliases: offsides, DOF (defensive offside), OOF (offensive offside), offside on free kick (OFK)
- Definition: A player is in or beyond the neutral zone when the ball is snapped. The play is not blown dead.
- Components: NFL rule 7-4-5, 5 yards. Because play goes on, the offense gets a "free play": it can keep the result or take the penalty. The NFL defines offside as "any part of his body... in the neutral zone" at the snap.
- Purpose / weak against: The free play lets the QB take a deep shot with no risk. Not an automatic first down in the NFL; the offense gets a first down only if the 5 yards reach the line to gain. NCAA: 5 yards. High school treats it as encroachment.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: named in game list per assignment (offside); exact member string not printed

### Encroachment [Proposed — game list not printed]
- Aliases: ENC
- Definition: Before the snap, a defender enters the neutral zone and touches an offensive player or the ball. The play never starts.
- Components: NFL rule 7-4-3, 5 yards. NFL definition: in the neutral zone and "contacts an offensive player or the ball prior to the snap".
- Purpose / weak against: Dead-ball foul that stops the snap. No AFD. NCAA: 5 yards and also covers an offensive player in the neutral zone after the snapper touches the ball. High school: any neutral-zone crossing counts.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: game list not printed — needs a re-read

### Neutral zone infraction [Proposed — game list not printed]
- Aliases: NZI
- Definition: A defender moves into the neutral zone and causes an offensive player to flinch, or gets a clear path to the QB or kicker. Officials blow the whistle at once.
- Components: NFL rule 7-4-4. Three cases: clear path to QB or kicker; entering the zone and making a nearby offensive player react; and the offense snapping in the last two minutes of a half before the defense is set. "Loss of five yards from line of scrimmage... enforced prior to snap."
- Purpose / weak against: Puts the false start on the defender who caused it. No AFD. NCAA and high school: 5 yards.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/neutral-zone-infraction, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Illegal formation [Proposed — game list not printed]
- Aliases: ILF, procedure (CFL)
- Definition: The offense lines up wrong, for example too few players on the line or eligible receivers in the wrong spots.
- Components: NFL rule 7-5-1 (scrimmage), 9-1-3 (scrimmage kick), 6-1-3 and 6-1-6 (free kick). 5 yards. The NFL can also apply it to a defense with too many players on the line on a field-goal try.
- Purpose / weak against: Keeps the seven-on-the-line and covered-receiver rules. NCAA and high school: 5 yards, with a limit of four backs.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Illegal shift [Proposed — game list not printed]
- Aliases: ISH
- Definition: Two or more offensive players shift and do not all come to a stop before the snap, or more than one player is moving at the snap.
- Components: NFL rule 7-4-7, 5 yards. NFL definition: "A shift is any simultaneous change of position or stance by two or more offensive players before the snap." Players must be still for one second after a shift.
- Purpose / weak against: Stops offenses from snapping while the defense is still adjusting to a shift. Not a foul in the CFL. NCAA and high school: 5 yards.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Illegal motion [Proposed — game list not printed]
- Aliases: ILM
- Definition: A player in motion is moving toward the line of scrimmage at the snap.
- Components: NFL rule 7-4-8, 5 yards.
- Purpose / weak against: Only one player may be in motion, and not forward (the CFL allows forward motion). NCAA and high school: 5 yards.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Delay of game [Proposed — game list not printed]
- Aliases: DOG, defensive delay of game (DOD), delay of kickoff (DOK)
- Definition: The ball is not snapped before the play clock runs out, or a player does something that holds up the next snap.
- Components: NFL rule 4-6, 5 yards. Snap within 40 seconds of the play clock starting, or 25 seconds after some stoppages. Other listed acts: staying on a downed runner, snapping before officials are set, slow huddle after a timeout, a defender's abrupt movement near the line to cause an offensive foul, spiking or throwing the ball after the down (except after a score), and touching the ball to delay the snap. Successive delays while time is in are a 15-yard unsportsmanlike foul (12-3-1(n)).
- Purpose / weak against: Keeps tempo legal. No AFD on the defense. CFL: 10 yards.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Too many men on the field [Proposed — game list not printed]
- Aliases: illegal participation, 12 men, OTM / DTM (offensive / defensive too many men)
- Definition: A team has more than 11 players on the field or in formation.
- Components: NFL rule 5-1-1. Offense with 12+ in formation for over three seconds, or defense with 12+ when the snap is imminent: 5 yards from the succeeding spot (dead ball). More than 11 during a live play: 5 yards from the previous spot. Coaches can challenge it (one of the few fouls that can be).
- Purpose / weak against: Offenses hurry to snap against a defense caught substituting. If the offense snaps before the defense was allowed to match a substitution, a defensive too-many-men foul is not enforced. NCAA: 5 yards. High school: 15 yards.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: game list not printed — needs a re-read

### Illegal substitution [Proposed — game list not printed]
- Aliases: ILS, too many men in formation/huddle
- Definition: A substitution breaks procedure: 12 in the huddle, a substitute not on the field numbers before the snap, a player leaving during the snap, or entering during a live ball.
- Components: NFL rules 4-7-2, 5-2-8, 5-3-2. 5 yards (12 in the huddle is from the succeeding spot). Using substitutes or fake substitutions to deceive is a separate 15-yard unsportsmanlike foul (12-3-1(k)); repeated illegal substitutions while time is in is also 15 (12-3-1(m)).
- Purpose / weak against: After an offensive substitution before the two-minute warning, the offense must let the defense respond before snapping. NCAA, high school, CFL: 5 yards.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Defensive pre-snap automatic first down exceptions [Proposed — new]
- Aliases: "no automatic first down" fouls
- Definition: In the NFL most defensive fouls give an automatic first down. A short list does not: offside, encroachment, neutral zone infraction, delay of game, illegal substitution, excess timeouts, running into the kicker and too many men.
- Components: For those fouls the offense gets a first down only if its net gain since the last first down, penalty included, reaches 10 yards. Otherwise the down is replayed.
- Purpose / weak against: Rule-engine flag per foul (afd: true/false). In 2025 the NFL rejected a Detroit proposal to remove the AFD for defensive holding and illegal contact.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes
- In game: game list not printed — needs a re-read

---

## Passing-play fouls

### Defensive pass interference (DPI) [Proposed — In game: named in game list, exact string not printed]
- Aliases: DPI, pass interference, PI
- Definition: A defender's act more than one yard past the line "significantly hinders an eligible player's opportunity to catch the ball" after a forward pass is thrown from behind the line and before it is touched.
- Components: NFL rule 8-5. Penalty: first down at the spot of the foul (a spot foul, any length). In the end zone, ball on the 1-yard line (if the previous spot was outside the 2). Contact within one yard of the line is not PI but may be holding.
- Purpose / weak against: The single biggest yardage foul in the NFL. NCAA: the lesser of 15 yards or the spot, ball on the 2 if in the end zone, plus AFD. High school: 15 yards, no AFD. Not reviewable for judgment since 2020 (reviewable only in 2019); spot and tipped-ball questions are challengeable.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/defensive-pass-interference, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: named in game list per assignment (DPI); exact member string not printed

### Offensive pass interference (OPI) [Proposed — In game: named in game list, exact string not printed] (filled 2026-12-11)
- Aliases: OPI, push-off, pick play
- Definition: An offensive player's act more than one yard past the line significantly hinders an eligible defender's chance to catch the ball. Applies from the snap until the ball is touched.
- Components: NFL rules 8-5-2, 8-5-4. 10 yards from the previous spot.
- Purpose / weak against: Polices push-offs and illegal picks. NCAA: 10 yards since 2026 (rule 7-3-8-b, cut from 15 yards per the NCAA's 2026 rule-changes list). CFL: 10 yards.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://operations.nfl.com/the-rules/nfl-video-rulebook/offensive-pass-interference, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: named in game list per assignment (OPI); exact member string not printed

### Illegal contact [Proposed — In game: named in game list, exact string not printed]
- Aliases: ICT, five-yard chuck rule
- Definition: Past five yards from the line, while the QB is in the pocket with the ball, a defender makes more than incidental contact with a receiver. Inside five yards, he may not hit the receiver from behind first or stay on him once the receiver is level.
- Components: NFL rule 8-4-3. "Loss of five yards and automatic first down."
- Purpose / weak against: NFL-only. NCAA and high school have no illegal contact foul, so press coverage can run with a receiver further downfield in college. 2025: the NFL kept the AFD.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/illegal-contact, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: named in game list per assignment (illegal contact); exact member string not printed

### Defensive holding [Proposed — In game: named in game list, exact string not printed] (filled 2026-12-11)
- Aliases: DH, holding (defense)
- Definition: A defender "tackles or holds any opponent other than a runner." It also covers grabbing and pulling a blocker aside on a punt or kick so a teammate can get through.
- Components: NFL rule 12-1-6. "Loss of five yards and an automatic first down." The 2026 NFL penalty table lists it among the 5-yard fouls (12-1-6); the AFD comes from the rule's own penalty line.
- Purpose / weak against: Commonly called on DBs grabbing receivers before the throw. NCAA rule 9-3-4: defenders may not use hands or arms to tackle, hold or illegally obstruct an opponent other than the runner; penalty "10 yards plus automatic first down if the first down is not in conflict with other rules." The approved rulings enforce it from the previous spot on scrimmage plays, or from the postscrimmage-kick spot when the foul is during a punt.
- Sources: https://www.sdcfoa.org/ncaa/rule-9-conduct-of-players-and-others-subject-to-the-rules/college-9-3-4, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://operations.nfl.com/the-rules/nfl-video-rulebook/defensive-holding, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: named in game list per assignment (defensive holding); exact member string not printed

### Offensive holding [Proposed — In game: named in game list, exact string not printed]
- Aliases: OH, holding (offense)
- Definition: A blocker uses hands or arms "to materially restrict an opponent or alter the defender's path or angle of pursuit", inside or outside the defender's frame.
- Components: NFL rule 12-1-3(c). 10 yards. Material restriction includes grabbing or tackling, hooking or twisting, and pulling to the ground. Accepted offensive holding in its own end zone is a safety.
- Purpose / weak against: The most common drive-killing foul. NCAA, high school, CFL: 10 yards.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/offensive-holding, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.dummies.com/sports/football/common-penalties-in-american-football/
- In game: named in game list per assignment (offensive holding); exact member string not printed

### Illegal use of hands [Proposed — game list not printed]
- Aliases: ILH, illegal hands to the face
- Definition: Using the hands illegally while blocking, warding off a block, covering a receiver or tackling, for example striking the head or face.
- Components: NFL: offense 10 yards (12-1-3(a)); defense 5 yards (12-1-7) plus AFD.
- Purpose / weak against: NCAA: 10 yards, AFD if by the defense against an eligible receiver; hands to the face is a 15-yard personal foul in NCAA. High school: 10 yards.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Intentional grounding [Proposed — In game: named in game list, exact string not printed]
- Aliases: ING, grounding
- Definition: A passer facing an imminent loss of yardage throws a pass not aimed at an originally eligible receiver.
- Components: NFL rule 8-2-1. Loss of down plus 10 yards from the previous spot, or loss of down at the spot of the pass if that is farther back. In the passer's own end zone: safety. Exception: a passer outside (or who has been outside) the pocket may throw away if the ball lands at or beyond the line of scrimmage extended. A QB under center may spike the ball immediately after the snap to stop the clock.
- Purpose / weak against: Prevents throwing away to dodge a sack inside the pocket. Triggers a 10-second runoff after the two-minute warning (NFL). NCAA: spot of foul and LOD. High school: 5 yards from the spot and LOD.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/intentional-grounding, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: named in game list per assignment (intentional grounding); exact member string not printed

### Illegal forward pass [Proposed — game list not printed]
- Aliases: IFP, illegal forward handoff (IFH)
- Definition: A forward pass thrown from beyond the line, a second forward pass on the same down, or a forward pass after a change of possession.
- Components: NFL rule 8-1-2. 5 yards from the spot of the foul plus loss of down. An illegal forward handoff (8-7-4) is 5 yards, with LOD if beyond the line or to an ineligible behind it. A backward pass thrown out of bounds to conserve time (8-7-2) also costs a down.
- Purpose / weak against: Challengeable in the NFL. NCAA and high school: 5 yards and LOD. CFL: 10 yards, down repeated.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: game list not printed — needs a re-read

### Ineligible receiver downfield [Proposed — game list not printed]
- Aliases: IDP (ineligible downfield pass), IDK (ineligible downfield on kick)
- Definition: An ineligible player, usually a lineman, is past the line before a forward pass is thrown (or downfield early on a scrimmage kick).
- Components: NFL rules 8-3-1 (pass) and 9-1-2 (kick). 5 yards.
- Purpose / weak against: Key constraint on RPOs, where linemen run-block while the QB throws. Replay assist (not coaches) can correct it in the NFL. NCAA and high school: 5 yards.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: game list not printed — needs a re-read

### Illegal touching of a forward pass [Proposed — game list not printed]
- Aliases: ITP, illegal touch (pass)
- Definition: A forward pass is first touched by an ineligible receiver, or by an eligible receiver who went out of bounds and came back.
- Components: NFL rule 8-1-8. 5 yards for an ineligible touching; loss of down only (no yardage) for an eligible receiver who went out and re-established.
- Purpose / weak against: NCAA: 5 yards; 5 yards and LOD if the eligible receiver went out voluntarily. High school: 5 yards and LOD.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Roughing the passer [Proposed — game list not printed]
- Aliases: RPS
- Definition: Unnecessary or violent contact with a passer after he releases the ball.
- Components: NFL rule 12-2-11. A rusher gets one step after the release, then must avoid contact. No slamming or driving the passer to the ground, no forcible hits to the head or neck, no lowering the head, and no forcible low hits at or below the knee unless blocked into him. A passer who leaves the pocket loses the one-step and low-hit protections. Penalty: "Loss of 15 yards and an automatic first down; disqualification, if flagrant."
- Purpose / weak against: Quarterback safety. Replay assist (not coaches) can correct head/neck hits in the NFL. NCAA and high school: 15 yards and AFD, enforced from the end of the run if the pass was complete, otherwise the previous spot.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/roughing-the-passer, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: game list not printed — needs a re-read

---

## Personal fouls and conduct

### Face mask [Proposed — game list not printed]
- Aliases: FMM, facemask
- Definition: Grasping an opponent's face mask or helmet opening and twisting, turning, pushing, pulling or controlling it.
- Components: NFL rule 12-2-15. A player who grabs the mask must let go at once. 15 yards, AFD if by the defense, DQ if flagrant.
- Purpose / weak against: In 2025 the NFL let replay assist reverse face-mask flags. NCAA: 15 yards, AFD if defense. High school: 15 for grasping and twisting, 5 for incidental grasping.
- Sources: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/facemask, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes
- In game: game list not printed — needs a re-read

### Horse-collar tackle [Proposed — game list not printed]
- Aliases: HC, horse collar
- Definition: Grabbing the inside collar at the back or side of the shoulder pads or jersey, or the jersey at the name plate or above, and pulling the runner toward the ground.
- Components: NFL rule 12-2-16. Does not apply to a runner in the pocket or in close-line play. Still a foul if the runner's knees buckle without his going all the way down. "Loss of 15 yards and an automatic first down."
- Purpose / weak against: Replay assist can reverse it (2025). NCAA: same. High school: 15 yards.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/horse-collar, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes
- In game: game list not printed — needs a re-read

### Hip-drop tackle [Proposed — In game: "hip_drop_tackle"] (filled 2026-12-11)
- Aliases: HDT, swivel hip-drop
- Definition: A banned tackling technique for bringing a runner down. The NFL rule reads: "It is a foul if a player uses the following technique to bring a runner to the ground."
- Components: NFL rule 12-2-18 (2026 penalty table: 15 yards; Video Rulebook: "Loss of 15 yards and an automatic first down"). Two elements, both needed: (1) the tackler grabs the runner with both hands or wraps him with both arms, and (2) unweights himself by swiveling and dropping his hips and lower body, landing on and trapping the runner's leg(s) at or below the knee (Yahoo Sports summary of the rule; the Video Rulebook page shows only the opening line). Competition Committee chair Rich McKay told officials to look for grab, control and the swivel that leaves the tackler unweighted. Adopted unanimously by NFL owners on March 25, 2024, at the Orlando league meeting, for the 2024 season, over the NFLPA's objection. NFL.com's safety-rules history lists it under 2024.
- Purpose / weak against: Player-safety rule aimed at lower-leg injuries. No NCAA counterpart was found in the sources read (the NCAA 2026 rule changes don't mention it).
- Sources: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/hip-drop-tackle, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://sports.yahoo.com/hip-drop-tackle-nfl-rules-192711604.html, https://www.ksat.com/sports/2024/03/25/nfl-owners-unanimously-approve-a-rule-that-bans-the-hip-drop-tackle/, https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002
- In game: `hip_drop_tackle` (exact match)

### Unnecessary roughness [Proposed — game list not printed]
- Aliases: UNR, personal foul
- Definition: Contact beyond what the play calls for.
- Components: NFL rule 12-2-8, 15 yards, AFD if by the defense. NFL sub-items: leg whip, forcibly contacting a player out of bounds, blocking a kicking-team player out of bounds, late or unnecessary contact on a runner or a player on the ground, contact to a player or kicker out of the play, and pulling an opponent off a pile. Striking, kicking or kneeing is 12-2-14 and punching is 12-3-1(a), both 15.
- Purpose / weak against: Ejection possible if flagrant. NCAA: 15 yards, AFD if defense.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Prohibited contact to a defenseless player [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: hit on a defenseless player, players in a defenseless posture
- Definition: Unnecessary contact against a player the rules list as defenseless, such as a passer in a passing posture.
- Components: NFL rule 12-2-9 ("Players in a Defenseless Posture"). The list covers passers, receivers in the act of catching (and running a route, since 2017), certain runners, kick returners fielding a kick in the air, players on the ground, kickers and punters, a QB after a change of possession, a player receiving a blindside block, a player protected from an illegal crackback, and the snapper on a field goal or try. Banned acts: forcibly hitting the head or neck with the helmet, facemask, forearm or shoulder (even if the first contact is lower, even if the tackler wraps); lowering the head to hit with the crown or hairline; and launching (leaving both feet to spring up into him and hitting with the helmet). "A standard of strict liability applies," even if the player ducks or curls up. Penalty: 15 yards and AFD; DQ if flagrant. Contact against a kick returner under 12-2-9(a)(6) is a combined "loss of ball and 15 yards" penalty.
- Purpose / weak against: Replay assist can correct defenseless-player hits (2025). NCAA defines a defenseless player as one whose position and focus make him especially vulnerable; "when in question" he is defenseless. Its examples add a stopped runner already held, a feet-first slider and a player going for a loose ball.
- Sources: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/defenseless-player, https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/the-rules/nfl-video-rulebook/roughing-the-passer, https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes
- In game: game list not printed — needs a re-read

### Impermissible use of the helmet (lowering the helmet / spearing) [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: UOH, spearing, targeting with the crown of the helmet, use of the helmet as a weapon
- Definition: Using the helmet to initiate contact, for example lowering the head to hit an opponent. Spearing is the older name.
- Components: NFL rule 12-2-10: 15 yards, AFD if by the defense, "The player may be disqualified." Incidental mask or helmet contact in a normal tackle or block is not a foul. Use of the helmet as a weapon is a separate 15-yard foul (12-2-17). Wikipedia says spearing was renamed "targeting with the crown of the helmet" from 2017. NFL.com's safety history: 2018 made lowering the head to start contact with the helmet a 15-yard foul (AFD if defense, possible DQ); 2023 widened the helmet rule to butting, ramming, spearing or forcible contact to the head or neck.
- Purpose / weak against: NCAA: 15 yards, AFD if defense (also renamed). CFL: 25 yards for head or neck contact.
- Sources: https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://operations.nfl.com/the-rules/nfl-video-rulebook/use-of-helmet, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Targeting (NCAA) [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: targeting and initiating contact
- Definition: Tackling with the crown of the helmet, initiating contact to an opponent's head or neck area, or a helmet-to-helmet hit. Offensive players can commit it too.
- Components: NCAA rules 9-1-3 and 9-1-4: 15 yards, AFD if defense, and disqualification once replay upholds it. Through 2025, a second-half targeting also cost the first half of the next game. 2026 (experimental): the first upheld targeting in a season costs only the rest of that game (no carryover); the second in a season costs the rest of the game and the first half of the next game; the third or later costs the rest of the game and a one-game suspension. For a second or later foul the conference may ask the national coordinator of officials for a video review; the suspension is vacated only if the DQ was clearly wrong. NFL: 15 yards, AFD if defense, ejection only if flagrant.
- Purpose / weak against: The main NCAA ejection rule. A designer might model NCAA targeting as "ejection pending replay confirm", with a per-season counter for 2026 rules.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://en.wikipedia.org/wiki/Targeting_(gridiron_football), https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Tripping [Proposed — game list not printed]
- Aliases: TRP
- Definition: Using the lower leg to trip an opponent.
- Components: NFL rule 12-2-14 (with striking, kicking and kneeing). 15 yards, AFD if defense.
- Purpose / weak against: Replay assist can correct it (2025). NCAA: 15 yards, AFD if defense, possible DQ if by the defense.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: game list not printed — needs a re-read

### Unsportsmanlike conduct [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: UNS, objectionable conduct (CFL)
- Definition: Unsporting acts or speech, usually without contact (with contact it becomes a personal foul).
- Components: NFL rule 12-3-1, 15 yards, AFD if defense. Listed acts include abusive language, violent or sexual gestures, prolonged celebration, using the ball as a prop, removing the helmet on the field, contact with an official, disconcerting signals, icing the kicker with an illegal timeout, goaltending a field goal, a kicker faking being roughed, and substitution tricks. 2025 additions: throat slash, simulating or brandishing a gun, and the "nose wipe". Non-player conduct is Rule 13 (15 yards). Rule text (Video Rulebook, 12-3-1): (a) swinging a punch, forearm or kick even without contact; (b) abusive, threatening or insulting words or gestures; (c) baiting or taunting; (d) violent gestures (throat slash, simulated gun, "nose wipe") or sexually suggestive acts; (e) unnecessary contact with an official, where shoving, pushing or striking an official is always a DQ. Items (a)–(h): 15 yards from the succeeding spot; (j)–(w): 15 from the succeeding spot if the ball was dead or the previous spot if in play. Defensive fouls are AFD; a flagrant act seen in full by an official is a DQ.
- Purpose / weak against: NCAA: 15 yards, AFD if defense. NCAA 2026 (9-2-1-a): officials judge acts against game administration, taunting and demeaning celebrations, and a shorter list is automatic: any gun-violence gesture, throat slash or nose wipe, removing the helmet after the ball is dead (except timeouts and equipment fixes), clear dead-ball contact fouls, and pulling or pushing an opponent off a pile. Since 2011, a live-ball UNS by a scorer before he crosses the goal line wipes out the touchdown, with enforcement from the spot of the foul. High school: 15 yards.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/non-football-act-fouls/, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes
- In game: game list not printed — needs a re-read

### Taunting [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: TAU, baiting or taunting
- Definition: Baiting or taunting acts or words toward an opponent.
- Components: NFL rule 12-3-1(c), 15 yards. The NFL defines taunting as a dead-ball foul whenever it happens. Rule text: two violations of 12-3-1(a) (swinging at an opponent), (b) (abusive language) or (c) (taunting) by the same player, before or during the game, mean disqualification on top of the yardage. Wikipedia says they count even if declined; the rule page read doesn't say.
- Purpose / weak against: Game AI can tie it to celebration or emotion events.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/non-football-act-fouls/, https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Palpably unfair act [Proposed — game list not printed]
- Aliases: unfair act, extraordinarily unfair act
- Definition: A clearly unfair act whose normal penalty would not undo its effect, such as a player off the bench tackling a runner headed for a touchdown.
- Components: NFL rules 12-3-4, 13-1-7 and Rule 17: the referee may award a score or set any penalty, and may disqualify. The NFL requires that the opponent would otherwise have scored. Repeated defensive fouls to stop a score can lead to a score being awarded (12-3-2). NCAA and high school: any penalty the referee chooses, up to forfeiture, not limited to scoring plays.
- Purpose / weak against: Edge case. A game can ignore it or treat it as "referee awards TD".
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/the-rules/nfl-rulebook/
- In game: game list not printed — needs a re-read

---

## Blocking fouls

### Block in the back [Proposed — In game: named in game list, exact string not printed] (filled 2026-12-11)
- Aliases: illegal block in the back, IBW (NFL code "Illegal Block Above the Waist"), illegal block (CFL)
- Definition: Blocking a player who is not the ball carrier from behind and above the waist.
- Components: NFL rule 12-1-3(b), 10 yards. Rule text: an offensive player may not block an opponent "(from behind) in the back above the opponent's waist", or push him from behind with hands or arms in a way that affects his movement, except in close-line play. It also applies to the kicking team while a scrimmage kick is in flight. Most often called on returns.
- Purpose / weak against: NCAA, high school, CFL: 10 yards. Same foul as IBW: the NFL Video Rulebook page for 12-1-3(b) is titled "Illegal Block Above the Waist" (code IBW), and the 2026 10-yard table lists the same rule as "Illegal block in the back".
- Sources: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/illegal-block-above-the-waist, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2
- In game: named in game list per assignment (block in the back); exact member string not printed

### Clipping [Proposed — game list not printed]
- Aliases: CLP
- Definition: Blocking a non-runner from behind at or below the waist.
- Components: NFL rule 12-2-1, 15 yards, AFD if defense. In close-line play an offensive blocker may clip above the knee but not at or below it. A side block, or a block on a defender who turned his back, is not clipping if he can still see or ward it off. Rolling up on a leg after a block is clipping.
- Purpose / weak against: NCAA: same. High school: 15 yards.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/clipping, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Chop block [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: CHB, high-low block
- Definition: An offensive high-low double team: one blocker hits a defender at the thigh or below while a teammate engages him above the waist, in either order.
- Components: NFL rule 12-2-5: "All chop blocks are illegal." 15 yards. Wikipedia: a safety if it happens in the offense's own end zone. NFL.com's safety history: chop blocks banned on all kicking plays in 2002, limited for backs outside the tackle box in 2015, and banned outright in 2016.
- Purpose / weak against: Protects linemen's knees on combination blocks. NCAA: 15 yards.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/chop-block, https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Illegal block below the waist [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: low block (LBL), illegal cut (ICU)
- Definition: A low block where the rules forbid one, such as on kicks or by players outside close-line play.
- Components: NFL rule 12-2-4 ("Blocking below the waist on kicks and changes of possession"), 15 yards. Banned: (1) either team after a change of possession; (2) the kicking team on a free kick, safety kick, fair-catch kick, punt, field goal or try; (3) the receiving team during such a kick down; (4) either team on a scrimmage down before a change of possession unless contact is in the tight end box (defined at 3-33, not read). Outside that box, contact below the waist is allowed only against a runner or a player trying to catch a pass. Illegal cut block (8-4-5, 12-2-3) is also 15.
- Purpose / weak against: Blocks below the waist are mostly limited to linemen near the ball. NCAA (2-3-2, 9-1-6): a block is below the waist when the first force lands below the waist of a player with a foot on the ground ("when in question, the contact is below the waist"). Before a change of possession, offensive linemen starting fully inside the tackle box (5 yards either side of the snapper, back to the end line) and stationary backs partly inside it may block low inside the box, which reaches 1 yard past the neutral zone, until the ball leaves the box; after the initial charge the contact must come from the front (the "10 o'clock to 2 o'clock" face). Defenders may block low only if stationary within 1 yard of the line inside the box, on the initial charge, or against a runner. On kicks and after any change of possession, low blocks only against the ball carrier. A player who leaves the box is outside it for the rest of the down. Penalty: 15 yards from the previous spot.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/low-block, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://www.sdcfoa.org/ncaa/rule-9-conduct-of-players-and-others-subject-to-the-rules/college-9-1-6, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Crackback block [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: ICB, illegal crackback
- Definition: A block by a player moving back toward the ball's original position against a defender, in a way the rule bans.
- Components: NFL rule 12-2-6, 15 yards (2026 table). Who: an offensive player who at the snap was set more than two yards outside a tackle, started in the backfield and then moved more than two yards outside a tackle, or was a back in motion at the snap (motion backs added in 2017 per NFL.com). What: moving back toward where the ball was snapped, he may not contact an opponent below the waist within five yards either side of the line of scrimmage; and a defender hit by a crackback is a defenseless player (12-2-9), so no forcible head or neck hits, crown-of-helmet hits or launching (head and neck protection added in 2012). Geometry is from a Football Nation USA rule explainer citing 12-2-6 items 1–2; the NFL text itself was not read.
- Purpose / weak against: Protects defenders who can't see a receiver coming back inside.
- Sources: https://www.footballnationusa.com/post/what-is-an-illegal-crackback-block-in-football-nfl-rule-explained, https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/defenseless-player, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Peel-back block [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: IPB, illegal peel back
- Definition: A block by a player moving back toward his own end line, against a defender, in a way the rule bans.
- Components: NFL rule 12-2-2, 15 yards. Rule text: "An offensive player cannot initiate contact on the side and below the waist against an opponent if:" (the page stops before the conditions). Note in the rule: if the blocker's near shoulder contacts the front of the opponent's body, the block is legal. History (NFL.com): 2005, a blocker who starts in the tackle box and moves outside it may not hit on the side or below the waist while moving toward his own end line from behind or the side; 2013, peel-back blocks below the waist became illegal inside the tackle box too; 2015, the rule covers all offensive players.
- Purpose / weak against: Typical on screens and reverses where a blocker turns back.
- Sources: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/illegal-peel-back-block, https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Blindside block [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: BLI, illegal blindside block
- Definition: A forcible block on an opponent who can't see it coming, of the kind the rule bans.
- Components: NFL rule 12-2-7, 15 yards (2026 table). Current shape (2019 rule, per NFL.com): a foul if a player starts a block while moving toward or parallel to his own end line and makes forcible contact with his helmet, forearm or shoulder. The defenseless-player rule (12-2-9) also protects a player receiving a "blindside" block "when the path of the offensive blocker is toward or parallel to his own end line." Older version (2009–2018): illegal only if the first contact was to the head or neck while approaching from behind or the side. The 12-2-7 text itself was not read.
- Purpose / weak against: Player-safety rule. Lets a sim flag "blocker moving back toward own goal + forcible upper-body contact".
- Sources: https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/defenseless-player, https://www.nfl.com/_amp/league-s-official-player-safety-rules-09000d5d81c8823a, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Assisting the runner [Proposed — game list not printed]
- Aliases: helping the runner
- Definition: A teammate pushes, pulls or lifts the ball carrier.
- Components: NFL rule 12-1-4, 10 yards. NCAA and high school: 5 yards. Wikipedia says the NFL last called it in 1991.
- Purpose / weak against: Context for pushing a ball carrier in a pile (the "tush push" debate in 2025 was tabled, not ruled on, per ESPN).
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2, https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes
- In game: game list not printed — needs a re-read

### Illegal batting and illegal kicking of the ball [Proposed — game list not printed]
- Aliases: BAT, KIK
- Definition: Intentionally batting or kicking a loose ball (or a pass or kick) outside the legal exceptions.
- Components: NFL rules 12-5-1 and 12-5-2, 10 yards; loss of down too if the offense does it behind the line.
- Purpose / weak against: Stops players batting fumbles forward. NCAA: 10 yards. High school: 15.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

---

## Kicking-play fouls

### Roughing the kicker / holder [Proposed — game list not printed]
- Aliases: RRK, roughing the holder
- Definition: A defender who did not block the kick roughs the kicker, holder or kicking leg.
- Components: NFL rules 12-2-12 (kicker) and 12-2-13 (holder), 15 yards and AFD. Kickers who fake being roughed get 15 (12-3-1(t)).
- Purpose / weak against: A designer's main punt-block risk. Replay assist can correct it (2025). NCAA: 15, AFD.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.dummies.com/sports/football/common-penalties-in-american-football/
- In game: game list not printed — needs a re-read

### Running into the kicker [Proposed — game list not printed]
- Aliases: RNK
- Definition: A lesser, unintentional bump of the kicker by a defender who did not block the kick.
- Components: NFL rule 12-2-12, 5 yards, no AFD.
- Purpose / weak against: The milder version of roughing. NCAA and high school: 5 yards. CFL: 10.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Roughing the snapper [Proposed — game list not printed] (filled 2026-12-11)
- Aliases: unnecessary contact on the long snapper
- Definition: On a punt or field goal, the defense hits the long snapper before he can regain balance and protect himself.
- Components: Wikipedia lists NFL, NCAA and high school as 15 yards and AFD. In the NFL it is not a separate foul: the 2026 penalty table has no snapper item. Instead, the snapper on a field goal or try is on the defenseless-player list in 12-2-9 (added in 2013 per NFL.com), so a forcible hit to his head or neck, a crown-of-helmet hit or launching is "unnecessary roughness: loss of 15 yards and an automatic first down". The NFL pages read cover only field goals and tries, not punts.
- Purpose / weak against: Protects the snapper, whose head is down.
- Sources: https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/defenseless-player, https://www.nfl.com/playerhealthandsafety/equipment-and-innovation/rules-changes/nfl-health-and-safety-related-rules-changes-since-2002, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Fair catch interference [Proposed — game list not printed]
- Aliases: FCI, interference with a fair catch
- Definition: The kicking team touches or obstructs a receiver who has signaled for a fair catch.
- Components: NFL rule 10-1-1, 15 yards. The NFL table lists it under "loss of ball and fifteen yards". Hitting a player after a fair catch (10-2-3) or blocking after the signal (10-2-2) are also 15.
- Purpose / weak against: Protects returners. Kickers' punt coverage AI needs a "give room" rule.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Kick catch interference [Proposed — game list not printed]
- Aliases: KCI, interference with the opportunity to make a catch
- Definition: The kicking team blocks a receiver's chance to catch a kick, whether or not a fair catch was signaled.
- Components: NFL rule 10-1-1, 15 yards; the receivers can also be awarded a fair catch (10-2-2). High-school deck: enforced from the spot of the foul.
- Purpose / weak against: Covers the "no fair catch signal" case; the CFL handles it with its "no yards" rule.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.lhsaa.org/siteuploads/editorimg/file/Officiating/FBPenaltyBasicsRevised8_7_23.pdf
- In game: game list not printed — needs a re-read

### Invalid fair catch signal [Proposed — game list not printed]
- Aliases: IFC, illegal fair catch signal
- Definition: A returner gives an improper signal, or waves and then runs after catching.
- Components: NFL rule 10-2-2, 5 yards (from the catch spot per Wikipedia). NCAA, high school, CFL: same.
- Purpose / weak against: Returner AI decision rule.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Leaping [Proposed — game list not printed]
- Aliases: LEA
- Definition: A defender who started at least a yard off the line leaps to block a field goal or try and lands on players.
- Components: NFL rule 12-3-1(o), (r), 15 yards, AFD. Not a foul if the defender was within a yard of the line at the snap. NCAA: 15, AFD if defense. High school and CFL: no such foul.
- Purpose / weak against: Kick-block AI constraint.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Leverage [Proposed — game list not printed]
- Aliases: LEV, picking up a teammate
- Definition: A defender jumps on or stands on a teammate or opponent, or is lifted by a teammate, to block a kick.
- Components: NFL rule 12-3-1(p), 15 yards, AFD; picking up a teammate is 12-3-1(q). Pushing a teammate on a scrimmage kick is also 15 (9-1-3). NCAA: 15.
- Purpose / weak against: Kick-block AI constraint.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

### Holding and illegal blocks on returns [Proposed — In game: named in game list, exact string not printed]
- Aliases: illegal blocking on free kick, illegal double team (IDT), illegal wedge (WED), holding on the return
- Definition: Fouls by the return team's blockers during a punt or kickoff return.
- Components: NFL: illegal blocking or use of hands on a free kick is 10 yards (6-2-1, 6-2-2); illegal double-team and illegal wedge on a free kick are 15. Holding and block in the back on returns use their normal yardage. Enforcement: the NFL calls a receiving-team foul during a scrimmage kick that crosses the line a "post-possession foul" if the receivers keep the ball. The high-school sources enforce it from the end of the kick or the foul spot, whichever is worse ("end of kick", see Enforcement).
- Purpose / weak against: Wipes out big returns. Key for the game's return simulation.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.lhsaa.org/siteuploads/editorimg/file/Officiating/FBPenaltyBasicsRevised8_7_23.pdf
- In game: named in game list per assignment (holding on returns); exact member string not printed

### Illegal touching of a kick, and kickoff-specific fouls [Proposed — game list not printed]
- Aliases: ITK, KOB (kickoff out of bounds), LZ (landing zone), OFK (offside on free kick), POK (player out of bounds on kick)
- Definition: Kicking-team touches and kickoff alignment fouls.
- Components: NFL: kicking team touching a free kick before it goes 10 yards, 5 yards (6-2-5). Kicking team touching a scrimmage kick is not a foul but gives the receivers the choice of the ball at that spot; inside the receivers' 5 it is a touchback (9-2-3). Kickoff out of bounds: receivers' ball at the inbounds spot or 25 yards from the kick spot. Kickoff short of the landing zone: inbounds spot, 25 yards from the kick spot, or where it landed. Onside kick untouched beyond the setup zone: 15 yards from the kicking team's restraining line. Kicking-team player voluntarily out of bounds: 5. NCAA does not treat first touching as a foul. Full kickoff rules belong to section 14.
- Purpose / weak against: Ties to the game's kickoff style (classic vs modern dynamic kickoff).
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: game list not printed — needs a re-read

---

## Clock and game-management fouls

### Clock manipulation (intentional fouls to manipulate the game clock) [Proposed — In game: "clock_manipulation"]
- Aliases: unsportsmanlike clock delay, "time restored and 15 yards"
- Definition: A team commits a foul on purpose to run time off the clock (for example holding late so the down is replayed and seconds burn).
- Components: NFL rule 12-3-3, a combination penalty: 15 yards and the game clock reset to where it was before the play. Wikipedia: the NFL closed this loophole in 2017, treating it as unsportsmanlike conduct and resetting the clock.
- Purpose / weak against: Stops teams trading 5–10 yards for clock. Pairs with the 10-second runoff.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Ten-second_runoff
- In game: `clock_manipulation` (exact match; the real rule has no single short name, see Nonstandard names)

### Excess timeout and icing the kicker [Proposed — game list not printed]
- Aliases: team timeout when not allowed, freezing the kicker
- Definition: Calling a timeout a team doesn't have, or a second timeout in the same dead-ball period.
- Components: NFL rule 4-5. After the two-minute warning a fourth or later timeout is an excess timeout: the first draws no yardage, the second and later are 5 yards. A second timeout in one dead-ball period is ignored. The defense calling an excess or second timeout to freeze a kicker is a 15-yard unsportsmanlike foul (12-3-1(v)), even if granted by mistake.
- Purpose / weak against: Timeout AI guardrail.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2
- In game: game list not printed — needs a re-read

### Delaying the start of a half [Proposed — game list not printed]
- Aliases: none found
- Definition: A team fails to be ready to start a half on time.
- Components: NFL rule 4-2-1(a), 15 yards. Not following coin-toss procedure loses the toss option for both halves and overtime.
- Purpose / weak against: Rare; a simulator can omit it.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: game list not printed — needs a re-read

---

## Nonstandard game names

1. **`clock_manipulation`:** The NFL wording is "intentional fouls to manipulate the game clock" (12-3-3), an unsportsmanlike-conduct foul with time restored. Assignment's "unsportsmanlike clock delay" alias isn't an NFL term.

---

## Uncertain

1. **Game foul list not printed.** The 60 fouls at rules/classic-pro.json:182-247 need a re-read to match every foul here. Possible hint: the NFL foul-code table (NFL.com 2025 tables) has 61 codes, from CHB to UNS, close to 60. The game's list includes `clock_manipulation`, which has no NFL foul code, so it isn't a straight copy.
2. **Full NFL rule text for Rules 12, 14, 15, 16 still not read (still unsourced after a second search).** Every NFL rulebook PDF (2014, 2023, 2024, 2026) is cut at 120,000 characters by the fetcher, which ends in Rule 5; the 2026 PDF host is blocked for direct download here, and operations.nfl.com has no per-rule HTML pages. Second pass filled what the NFL publishes in HTML: the 2026 penalty tables (rule numbers) and Video Rulebook pages quoting single Rule 12 articles. Fouls with no Video Rulebook page read still rest on the tables and press.
3. **Peel-back conditions (partly filled):** the Video Rulebook quotes the opening line of 12-2-2 and its near-shoulder note but stops before the list of conditions; the conditions in the entry come from NFL.com's year-by-year history.
4. **Crackback geometry (partly filled):** the two-yards-outside-the-tackle and five-yard-zone details come from a rule explainer site citing 12-2-6, plus NFL.com's 2017 change; the NFL article text itself was not read.
5. **Blindside block (partly filled):** sourced to NFL.com's 2019 change and the defenseless-player article; the 12-2-7 text itself was not read.
6. **Hip-drop:** adoption (March 25, 2024) and elements now sourced; the Video Rulebook page shows only the opening line, so the elements are from Yahoo's summary and McKay's description. No NCAA rule found (still unsourced after a second search).
7. **Roughing the snapper on punts:** the NFL pages read protect the snapper only on field goals and tries (still unsourced after a second search for punts).
8. **Declined fouls toward the NFL two-foul DQ:** Wikipedia says they count; the rule page read is silent (still unsourced after a second search).
