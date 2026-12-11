# Rules part B: enforcement, ejections, overtime, replay, coin toss, clock — research for bible [Proposed]
Researched 2026-12-11. Part B of 2 (split for size; part A is 15a-fouls.md). Counts: Enforcement 14 · Ejections 3 · Overtime 6 · Instant replay 7 · Coin toss 5 · Clock rules 6 · Nonstandard game names 8 notes · Uncertain 8 notes.

Game match: the game's 60 fouls (rules/classic-pro.json:182-247) were not printed. Only `false_start`, `hip_drop_tackle` and `clock_manipulation` are known by exact string. The assignment also names offside, offensive holding, defensive holding, illegal contact, DPI, OPI, intentional grounding, block in the back and holding on returns as fouls on the game list, so those entries say "named in game list, exact string not printed". Every other foul says "game list not printed — needs a re-read". The enforcement, overtime, replay, coin toss and runoff member names were printed and are matched exactly.

Notes on sources: every URL below was fetched and read for this file. The NFL baseline is the 2025 penalty summary tables on NFL.com (yardage plus rule numbers for every foul, and the NFL foul-code table), the 2026 rulebook landing page and 2026 rulebook PDF on operations.nfl.com, the 2024 NFL rulebook PDF (only Rules 1–5 could be read: periods, coin toss, clock, timeouts, play clock, runoff, substitution, definitions), and the NFL Video Rulebook pages for single fouls. NCAA and high-school differences come mainly from Wikipedia's "Penalty (gridiron football)" table, which compares NFL, NCAA, NFHS and CFL side by side. The NFL rulebook PDFs cut off after Rule 5 when fetched, so NFL Rules 12, 14, 15 and 16 text was never read directly. For those, the file uses the NFL.com penalty tables, Video Rulebook pages, ESPN, NBC Sports (PFT), Fox Sports and Wikipedia. The "three-and-one" and "end of kick" enforcement entries lean on two high-school officiating sources (a Louisiana HSAA PDF and an SCFOA training deck); NFL and NCAA use the same idea in their own words, but no NFL or NCAA page read spelled it out. This is flagged in each entry. The web-search budget ran out partway through, so a few gaps could not be chased (see Uncertain).

Second pass (2026-12-11): every NFL rulebook PDF tried (2014, 2023, 2024, 2026) is cut by the fetcher at 120,000 characters, inside Rule 5, and operations.nfl.com has no per-rule HTML pages, so NFL Rules 14–16 text is still unread. The pass re-read Rule 4 in the 2024 PDF (coin toss 4-2, runoff 4-7), and read the 2026 rulebook page's penalty tables (https://operations.nfl.com/the-rules/nfl-rulebook/index.html), the NFL Video Rulebook's unsportsmanlike-conduct page (12-3-1 with its disqualification clauses), Pro Football Talk on the 2026 overtime coin toss, and a rule explainer citing NFL 14-5 on double fouls. NCAA side: the 2026 NCAA Football Rules and Interpretations book (Rules 1–2 only: its definitions name the Three-and-One Principle, basic spot, postscrimmage kick spot and extra periods), the NCAA's 2026 rule changes, the SDCFOA's NCAA rule pages (3-1-1 coin toss, 3-2-3 extension of periods) and ESPN on NCAA ejections. Entries changed in this pass end in "(filled 2026-12-11)".

Key to yardage: AFD = automatic first down; LOD = loss of down; DQ = disqualification. "NFL" is the default; NCAA differences follow.

---

## Enforcement

### Previous spot [Proposed — In game: "previous"]
- Aliases: line of scrimmage enforcement
- Definition: "The spot at which the ball was last put in play," usually the line of scrimmage of the down.
- Components: Used for most fouls on pass plays and most offensive fouls before a change of possession. NFL examples: offensive holding, OPI, and live-ball too many men (5 yards from the previous spot).
- Purpose / weak against: The default spot for the game's foul table.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.lhsaa.org/siteuploads/editorimg/file/Officiating/FBPenaltyBasicsRevised8_7_23.pdf
- In game: `previous` (exact match)

### Spot of foul [Proposed — In game: "spot"]
- Aliases: spot foul
- Definition: "The spot at which a foul was committed or, by rule, is considered to have been committed."
- Components: Used for DPI (NFL), intentional grounding, illegal forward pass, offensive fouls behind the basic spot, and kick catch interference.
- Purpose / weak against: Big swings: NFL DPI 40 yards downfield gives the ball 40 yards downfield.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://docs.google.com/presentation/d/1YMLQl3_NV0w9RRDQer2IMn948i6urMEt/htmlpresent
- In game: `spot` (matches "spot of foul"; shortened name, see Nonstandard names)

### Succeeding spot [Proposed — In game: "succeeding"]
- Aliases: next spot
- Definition: "The spot at which the ball will next be put in play."
- Components: Used for dead-ball fouls, unsportsmanlike and non-player fouls, pre-snap dead-ball fouls (12 in formation, 12 in the huddle), and excess timeouts. Can carry over to the try or the next kickoff.
- Purpose / weak against: Handles post-whistle fouls without changing the down's result.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.lhsaa.org/siteuploads/editorimg/file/Officiating/FBPenaltyBasicsRevised8_7_23.pdf
- In game: `succeeding` (exact match)

### Basic spot and end of run [Proposed — new] (filled 2026-12-11)
- Aliases: basic enforcement spot
- Definition: The NFL's reference point, by play type, for deciding where a foul is enforced.
- Components: NFL: "a reference point for specific types of plays." On a fumble or backward pass, that spot is normally the basic spot; defensive fouls and offensive fouls ahead of it are enforced from there, and offensive fouls behind it from the foul spot. High-school sources: on running plays the basic spot is the end of the run (a handoff does not end a run; a fumble or pass does).
- Purpose / weak against: Needed to place run-play fouls correctly. NCAA's roughing-the-passer rule uses end of run if the pass is completed. NCAA rulebook definition: the basic spot is "a reference point" for finding the enforcement spot under the Three-and-One Principle; rule 10-2-2-d lists the basic spot for each kind of play (not read).
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.footballnationusa.com/post/where-is-an-nfl-penalty-enforced-after-a-fumble-or-lateral, https://docs.google.com/presentation/d/1YMLQl3_NV0w9RRDQer2IMn948i6urMEt/htmlpresent, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: new (supports `three_and_one`)

### Three-and-one principle [Proposed — In game: "three_and_one"] (filled 2026-12-11)
- Aliases: all-but-one principle, 3-and-1
- Definition: Fouls are enforced from the basic spot, except one case: an offensive foul behind that spot is enforced from the foul spot.
- Components: Four cases (foul by offense or defense, ahead of or behind the basic spot); three use the basic spot, one uses the foul spot. The 2023 high-school rule now limits most scrimmage-down fouls to no further back than the previous spot. The NCAA rulebook uses the name itself: the Three-and-One Principle applies whenever a penalty statement doesn't name its own enforcement spot (rule 10-2-2-c, not read). The NFL uses the basic-spot idea in its own words.
- Purpose / weak against: Stops a long run being kept when the offense fouled behind it, without over-punishing.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://www.lhsaa.org/siteuploads/editorimg/file/Officiating/FBPenaltyBasicsRevised8_7_23.pdf, https://www.footballnationusa.com/post/where-is-an-nfl-penalty-enforced-after-a-fumble-or-lateral
- In game: `three_and_one` (exact match; official NCAA term)

### End of kick (post-scrimmage kick / post-possession foul) [Proposed — In game: "end_of_kick"] (filled 2026-12-11)
- Aliases: postscrimmage kick enforcement (PSK), post-possession foul (NFL)
- Definition: Receiving-team fouls during a scrimmage kick are enforced from the spot where the kick ended, so the kicking team does not get the ball back.
- Components: NFL definition: a receiving-team foul during a scrimmage kick that crosses the line is a post-possession foul if the receivers don't lose the ball later in the down. NCAA rulebook: the postscrimmage kick spot is where the kick ends if it ends in the field of play, or the receivers' 20 if it ends in their end zone; for an untouched missed field goal that dies beyond the neutral zone it is the previous spot (if on or beyond the receivers' 20) or else the 20. NCAA's holding rulings enforce a receiving-team hold during a punt from that spot. High-school sources: basic spot is where the kick ends; fouls behind it are enforced from the foul spot (3-and-1).
- Purpose / weak against: Explains why a holding flag on a punt return backs the returners up instead of re-kicking.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://www.sdcfoa.org/ncaa/rule-9-conduct-of-players-and-others-subject-to-the-rules/college-9-3-4, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.lhsaa.org/siteuploads/editorimg/file/Officiating/FBPenaltyBasicsRevised8_7_23.pdf, https://docs.google.com/presentation/d/1YMLQl3_NV0w9RRDQer2IMn948i6urMEt/htmlpresent
- In game: `end_of_kick` (exact match; officials' term, see Nonstandard names)

### Half the distance to the goal [Proposed — new]
- Aliases: half-the-distance
- Definition: A penalty can't move the ball more than half the distance to the offended-against team's goal line.
- Components: When the yardage would exceed that, the ball goes half the distance instead. Intentional grounding uses spot of the pass if that's more than half the distance. Some end-zone fouls give a safety instead. Repeated half-distance fouls to stop a score can bring a palpably-unfair award.
- Purpose / weak against: Must be in the foul engine for goal-line situations.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://operations.nfl.com/the-rules/nfl-video-rulebook/intentional-grounding, https://www.nfl.com/news/2025-rulebook-part-2
- In game: new

### Dead-ball fouls [Proposed — new]
- Aliases: post-whistle fouls
- Definition: Fouls in the continuing action after a down ends, plus taunting at any time.
- Components: Enforced from the succeeding spot. Fouls during a play do not offset fouls after the whistle. Personal fouls during an opponent's scoring play are enforced on the next free kick (NFL 14-2-3).
- Purpose / weak against: Separate queue in the foul engine.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2
- In game: new

### Offsetting fouls (double fouls) [Proposed — new] (filled 2026-12-11)
- Aliases: double foul, offsetting penalties
- Definition: Both teams foul during the same down; the fouls cancel and the down is replayed.
- Components: If one team commits several fouls (a multiple foul), only one is enforced. NFL 14-5-1: a double foul with no change of possession offsets and the down is replayed from the previous spot; neither team may decline, and yardages are not netted. The 2026 NFL table files it under "Replay Penalties: double foul without change of possession (14-5-1)". 15-vs-5 exception (NFL 14-5-1 per a rule explainer citing the 2026 book): if one foul is 15 yards and the other 5, and the 5-yard foul carries no AFD, loss of down or 10-second runoff and isn't a spot foul, the 15-yard foul is enforced from the previous spot and the 5 is ignored. With a change of possession (14-5-2), the team that last gained the ball keeps it and its own foul is enforced if it had "clean hands" (no foul before gaining possession); otherwise the fouls offset and the down is replayed. Dead-ball fouls by both teams in continuing action can offset at the succeeding spot while the down counts. The CFL nets the yardage instead.
- Purpose / weak against: Needed so simultaneous flags resolve deterministically.
- Sources: https://www.footballnationusa.com/post/nfl-offsetting-penalties-double-fouls-clean-hands, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2
- In game: new

### Accept or decline [Proposed — new]
- Aliases: penalty option
- Definition: The offended team may decline a penalty and keep the play's result.
- Components: The referee may ask the offended captain. Offside gives the "free play" option. The defense may decline the 10-second runoff but keep the yardage.
- Purpose / weak against: AI choice step after every flag.
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: new

### Automatic first down and loss of down [Proposed — new]
- Aliases: AFD, LOD
- Definition: Penalty add-ons: a defensive foul can hand the offense a new set of downs; some offensive fouls cost the down.
- Components: NFL loss of down fouls: intentional grounding, illegal forward pass or handoff, illegal batting or kicking behind the line, backward pass out of bounds to conserve time, kick from beyond the line, and (without yardage) an eligible receiver who went out and came back touching the pass. AFD exceptions are listed under Pre-snap fouls.
- Purpose / weak against: Two booleans per foul.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: new

### Fouls and scoring [Proposed — new]
- Aliases: safety by penalty, score not allowed
- Definition: How fouls interact with scores.
- Components: NFL: offensive foul enforced behind its own goal line is a safety (11-5-1, 14-2-2); intentional grounding in its own end zone is a safety. A foul by the scoring team on the last down of a half with no extension means no score. A defensive foul on a try that would be a safety leads to a replay. The offense cannot score directly from a penalty; the ball goes to the 1 or 2.
- Purpose / weak against: Edge cases a sim must handle.
- Sources: https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: new

### Spot-foul DPI: NFL vs college [Proposed — new]
- Aliases: "spot of foul pro vs college"
- Definition: The main enforcement difference between the levels.
- Components: NFL: DPI is a spot foul of any length, plus AFD; in the end zone, the 1-yard line. NCAA: the lesser of 15 yards or the spot, plus AFD; in the end zone, the 2-yard line. High school: 15 yards, no AFD.
- Purpose / weak against: Game setting "DPI enforcement: spot / capped at 15".
- Sources: https://en.wikipedia.org/wiki/Penalty_(gridiron_football), https://www.nfl.com/news/2025-rulebook-part-2
- In game: matches the assignment's "spot of foul pro vs college"; exact member string not printed

### Untimed down (extending a period) [Proposed — new] (filled 2026-12-11)
- Aliases: extension of a period
- Definition: If time expires on a down with an accepted defensive foul, the period is extended by one untimed down.
- Components: NFL rule 4-8. More than one untimed down can happen. Defensive fouls, offensive fair-catch interference or illegal touching, and double fouls on the last play can extend the period. NCAA 3-2-3-a: a period is extended by an untimed down when time runs out during a down with an accepted live-ball foul (but not, if the offended team chooses, when the team in possession fouls and the penalty includes loss of down), offsetting fouls, an inadvertent whistle, or a fair catch where the receivers choose a fair catch kick. Points scored on the untimed down count as on any down. The NCAA rulings: a touchdown as time expires is followed by its try; a dead-ball foul after the try doesn't extend the period (its penalty goes to the next kickoff); a live-ball foul during the try may let the try be repeated. NCAA 2026 adds the fair catch kick: a fair catch as time expires in a half allows one untimed place kick or drop kick from the catch spot (no tee), worth 3 points through the uprights.
- Purpose / weak against: Key end-of-half case.
- Sources: https://www.sdcfoa.org/ncaa/rule-3-periods-time-factors-and-substitutions-1/college-3-2-3a, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: new

---

## Ejections

### Disqualification for flagrant fouls (NFL) [Proposed — new] (filled 2026-12-11)
- Aliases: DSQ, ejection
- Definition: A player is removed from the game for a flagrant foul.
- Components: NFL rules list "disqualification, if flagrant" for roughing the passer, face mask and impermissible use of the helmet. The NFL preface describes flagrant as "extremely objectionable, conspicuous, unnecessary, avoidable, or gratuitous." Rule 12-4 covers automatic disqualification (text not read). Fighting: the NFL rule has no item named "fighting"; swinging a punch, forearm or kick at an opponent, even without contact, is 12-3-1(a), 15 yards, with DQ if flagrant and seen in full by an official; shoving, pushing or striking an official is always a DQ (12-3-1(e)). NCAA (ESPN): anyone who takes part in a fight is ejected, and a second-half fight also costs the first half of the next game; flagrant personal fouls mean ejection too, even before the game or between periods, with an automatic conference video review. The ejected player must leave the field and bench area. 2026: League personnel may consult the on-field officials about disqualifying a player for flagrant acts, even if no flag was thrown (19-2). Ejections are reviewable.
- Purpose / weak against: Rare event in a sim; can trigger depth chart changes.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/non-football-act-fouls/, https://africa.espn.com/college-football/story/_/id/39345217/what-college-football-ejection-suspension-rules-ncaa, https://operations.nfl.com/the-rules/nfl-video-rulebook/roughing-the-passer, https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/facemask, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://static.www.nfl.com/image/upload/fl_attachment/league/tqivdkzt9mu6wdgsh1ku.pdf, https://operations.nfl.com/the-rules/nfl-rulebook/, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: new

### Two unsportsmanlike fouls (NFL) [Proposed — new] (filled 2026-12-11)
- Aliases: two-strike rule
- Definition: A player with two taunting, abusive-language or certain non-contact unsportsmanlike fouls in one game is disqualified.
- Components: NFL rule text (12-3-1): two violations of (a) swinging a punch, forearm or kick, (b) abusive, threatening or insulting language or gestures, or (c) baiting or taunting, by the same player before or during the game, mean disqualification on top of the yardage. Adopted in March 2016, first as a one-year trial (CBS Sports). Wikipedia says the fouls count even if declined; the rule page read doesn't say. NCAA: a player or coach with two unsportsmanlike conduct fouls in one game is ejected (ESPN; the 2026 NCAA rulebook's points of emphasis repeat it for coaches). High school: two unsportsmanlike fouls by one person also mean ejection.
- Purpose / weak against: Simple counter per player.
- Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/non-football-act-fouls/, https://www.cbssports.com/nfl/news/nfl-passes-two-strike-automatic-ejection-rule-for-the-2016-season/, https://africa.espn.com/college-football/story/_/id/39345217/what-college-football-ejection-suspension-rules-ncaa, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://en.wikipedia.org/wiki/Penalty_(gridiron_football)
- In game: new

### Targeting ejection (NCAA) [Proposed — new] (filled 2026-12-11)
- Aliases: targeting DQ
- Definition: An NCAA targeting foul ejects the player automatically, after replay confirms it.
- Components: Through 2025, second-half targeting also cost the first half of the next game. 2026 (experimental, rules 9-1-3 and 9-1-4): first upheld targeting in a season = rest of that game only; second = rest of the game plus first half of the next game; third or more = rest of the game plus a one-game suspension. The player may stay on the sideline. A conference can ask the national coordinator to review a second-or-later DQ; it is vacated only if clearly wrong.
- Purpose / weak against: College-mode rule; needs a per-player season counter under 2026 rules.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://africa.espn.com/college-football/story/_/id/39345217/what-college-football-ejection-suspension-rules-ncaa, https://en.wikipedia.org/wiki/Targeting_(gridiron_football)
- In game: new

---

## Overtime

### Sudden death [Proposed — In game: "sudden_death"]
- Aliases: true sudden death
- Definition: First score of any kind wins.
- Components: The 1958 NFL Championship was the first NFL overtime game, played sudden death. Sudden-death overtime was added to the NFL regular season in 1974, a 15-minute period. PFT: it lasted until the 2010 playoffs and the 2012 regular season, when modified rules took over (ESPN dates it 1974–2010).
- Purpose / weak against: Coin-toss winner could win on a first-drive field goal, which drove later changes.
- Sources: https://www.nbcsports.com/nfl/profootballtalk/news/2025-nfl-overtime-rules-how-does-it-work-rule-changes-for-2025-season-explained, https://www.espn.com/nfl/story/_/id/39111637
- In game: `sudden_death` (exact match)

### Modified sudden death (first-possession rule) [Proposed — In game: "modified_first_possession"]
- Aliases: modified sudden death
- Definition: A touchdown on the first possession wins; a first-possession field goal does not, and the other team gets the ball. After that, next score wins.
- Components: Playoffs from 2010; regular season from 2012 (PFT). Regular-season OT cut from 15 to 10 minutes in 2017. A kickoff counts as the receivers' opportunity to possess. A defensive score (e.g. safety) on the first possession wins.
- Purpose / weak against: The NFL's rule until 2022 (playoffs) and 2024 (regular season).
- Sources: https://www.nfl.com/news/nfl-overtime-rules-09000d5d827ee2c0, https://www.espn.com/nfl/story/_/id/39111637, https://www.nbcsports.com/nfl/profootballtalk/news/2025-nfl-overtime-rules-how-does-it-work-rule-changes-for-2025-season-explained
- In game: `modified_first_possession` (exact match; real name is "modified sudden death", see Nonstandard names)

### Both teams possess — NFL regular season (2025) [Proposed — In game: "both_possess"] (filled 2026-12-11)
- Aliases: guaranteed possession
- Definition: Each team gets a possession even if the first team scores a touchdown; then next score wins.
- Components: Adopted for the 2025 regular season (Philadelphia proposal). Coin toss: the winner must kick, receive or pick a goal; deferring is allowed only on the pregame toss (Pro Football Talk on a September 2026 Colts–Chiefs toss where a captain said "defer" and the referee made him choose). One 10-minute period; if the first team uses all 10 minutes, the other team never gets the ball. Only a defensive score ends the game on the first possession. Two timeouts per team. No coaches' challenges. A tie stands if still level after 10 minutes (e.g. Packers–Cowboys 40-40, Week 4, 2025).
- Purpose / weak against: Removes the coin-toss edge but keeps the clock cap.
- Sources: https://nbcsports.com/nfl/profootballtalk/rumor-mill/news/patrick-mahomes-tried-to-take-advantage-when-colts-captain-didnt-know-ot-coin-toss-rule, https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes, https://www.nbcsports.com/nfl/profootballtalk/news/2025-nfl-overtime-rules-how-does-it-work-rule-changes-for-2025-season-explained, https://edge-operations.nfl.com/rules-officiating/featured-rules, https://www.espn.com/nfl/story/_/id/39111637
- In game: `both_possess` (exact match)

### NFL playoff overtime [Proposed — new] (filled 2026-12-11)
- Aliases: postseason overtime
- Definition: Both teams get a possession, and periods continue until there is a winner.
- Components: Adopted in 2022 after the Chiefs–Bills divisional game. 15-minute periods; play carries into a second period if needed. Three timeouts per half (each two periods is a half). After the second period there's a new kickoff, and the toss loser chooses. Two-minute break between periods. End-of-half timing applies at the end of the second and fourth periods. After four periods, another coin toss and next score wins. A possession still going when a 15-minute period ends carries into the next period. A defensive safety on the first possession ends the game. Two-minute warning at 2:00 of the second period. PFT's 2026 playoff explainer lists "defer" among the toss options, but PFT's report on the 2026 regular-season toss says deferring is pregame-only; the rule text (16-1) was not read, so treat OT deferral as not allowed.
- Purpose / weak against: Use for playoff mode. Could be a variant of `both_possess`.
- Sources: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/2026-nfl-playoffs-and-super-bowl-overtime-rules-explained, https://nbcsports.com/nfl/profootballtalk/rumor-mill/news/patrick-mahomes-tried-to-take-advantage-when-colts-captain-didnt-know-ot-coin-toss-rule, https://www.nbcsports.com/nfl/profootballtalk/news/2025-nfl-overtime-rules-how-does-it-work-rule-changes-for-2025-season-explained, https://www.espn.com/nfl/story/_/id/39111637
- In game: close to `both_possess` (playoff variant; no separate member printed)

### NCAA alternating possessions from the 25 [Proposed — In game: "alternating"] (filled 2026-12-11)
- Aliases: college overtime
- Definition: Each team gets one possession from the opponent's 25-yard line per overtime period, with no game clock; whoever leads after both possessions wins.
- Components: Coin toss (NCAA rulebook definition of extra periods): the winner picks offense, defense, or the end of the field used for both possession series; the loser takes the remaining choice in the first extra period and gets first choice in later even-numbered periods. Each series starts at the opponent's 25, snapped on or between the hash marks. One timeout per team per overtime; regulation timeouts don't carry over. A possession ends on a score or failure to make a first down. Second overtime: a touchdown must be followed by a two-point try (since 2021). Teams usually choose defense first. Used since the 1996 season (first game the 1995 Las Vegas Bowl). No ties.
- Purpose / weak against: College mode.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://africa.espn.com/college-football/story/_/id/39111711/what-ncaa-college-football-rules, https://www.si.com/fannation/college/cfb-hq/news/college-football-overtime-rules
- In game: `alternating` (exact match)

### Two-point shootout (NCAA, third overtime on) [Proposed — new]
- Aliases: two-point conversion shootout
- Definition: From the third overtime, teams alternate single two-point tries instead of drives until one converts and the other doesn't.
- Components: Introduced 2019 from the fifth overtime; moved to the third overtime in 2021. Prompted by the seven-overtime Texas A&M 74–LSU 72 game (2018), for player safety.
- Purpose / weak against: Part of the college `alternating` mode.
- Sources: https://africa.espn.com/college-football/story/_/id/39111711/what-ncaa-college-football-rules, https://www.cbssports.com/college-football/news/ncaa-changes-college-football-overtime-rules-2-point-tries-required-in-second-ot-then-2-point-shootouts, https://www.si.com/fannation/college/cfb-hq/news/college-football-overtime-rules
- In game: close to `alternating` (sub-stage)

---

## Instant replay

### Coach's challenge [Proposed — new] (filled 2026-12-11)
- Aliases: red flag
- Definition: A head coach asks for a review of an on-field ruling.
- Components: NFL: two challenges per game; a third if either of the first two succeeds (2024 change; before, both had to succeed). Must have a timeout left. Lost challenge costs a timeout; won challenge doesn't. Must be made before the next snap. Not allowed in the last two minutes of either half or in overtime. Challenging an unchallengeable play, or with no challenges or timeouts left, is an unsportsmanlike foul (since 2005). NCAA 2026 (12-5-1-b): the coach challenges by taking a team timeout before the next snap; two challenges per game, a third if at least one of the first two wins; a timeout must be available and a winning challenge doesn't cost it (before 2026, one challenge per game).
- Purpose / weak against: Sim AI decision point.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football, https://www.profootballnetwork.com/what-are-the-nfls-challenge-rules-breaking-down-what-can-and-cannot-be-reviewed/
- In game: new

### Booth review: last two minutes and overtime [Proposed — In game: "last_two_minutes", "overtime"]
- Aliases: replay assistant review, booth buzz
- Definition: In the last two minutes of each half and in overtime, only the replay official starts reviews.
- Components: Coaches need no challenge or timeout. A review that stops the clock in the final two minutes, when it would not otherwise have stopped, can trigger a 10-second runoff. Reviews are centralized in New York (Art McNally GameDay Central) since 2014, and New York has made final rulings since 2017.
- Purpose / weak against: The game's replay scope flags.
- Sources: https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football, https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025, https://edge-operations.nfl.com/rules-officiating/instant-replay/process
- In game: `last_two_minutes`, `overtime` (exact match)

### Automatic review: scoring plays, turnovers [Proposed — In game: "scoring plays", "turnovers"]
- Aliases: booth-only reviews
- Definition: Certain plays are reviewed from the booth without a challenge.
- Components: Scoring plays since 2011; turnovers since 2012. Also tries, fourth-down failures (turnovers on downs) and disqualifications. Coaches can't challenge these.
- Purpose / weak against: Match the game's replay scope list.
- Sources: https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football, https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025, https://www.profootballnetwork.com/what-are-the-nfls-challenge-rules-breaking-down-what-can-and-cannot-be-reviewed/
- In game: scoring plays, turnovers (game list says "..." so the rest is unknown)

### Reviewable plays [Proposed — new]
- Aliases: reviewable rulings
- Definition: What replay can change.
- Components: Catch, incompletion or interception; out of bounds; first-down spot; loose-ball recovery; touching of passes and kicks; forward pass vs fumble; down by contact; illegal forward pass; player count at the snap; clock issues; game administration (down, foul spot, enforcement). Challengeable fouls: too many men, illegal forward pass or handoff, illegal punt, illegal touching, kickoff landing zone and out of bounds, and only the spot or tipped-ball question on DPI and OPI.
- Purpose / weak against: Standard of proof: "incontrovertible visual evidence".
- Sources: https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football, https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: new

### Non-reviewable plays [Proposed — In game: "not reviewable holding, PI..."]
- Aliases: judgment calls
- Definition: Most penalty calls can't be reviewed.
- Components: Holding, offside, false start, unnecessary roughness, illegal formation and pass interference judgment are not reviewable. PI was reviewable only in 2019.
- Purpose / weak against: Matches the game's "not reviewable" list.
- Sources: https://www.profootballnetwork.com/what-are-the-nfls-challenge-rules-breaking-down-what-can-and-cannot-be-reviewed/, https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football
- In game: matches "not reviewable holding, PI..." (full list not printed)

### Replay assist [Proposed — new]
- Aliases: replay assistance rule
- Definition: The booth can quickly correct some on-field calls without a stoppage.
- Components: 2025: can reverse flags for defenseless-player hits, face mask, horse collar, tripping, and running into or roughing the kicker; cannot add flags for uncalled fouls. Fox lists replay-assist-only items as ineligible downfield, roughing the passer and unnecessary roughness for head or neck hits, sideline unnecessary roughness, illegal contact and intentional grounding.
- Purpose / weak against: A sim could model it as a chance to wipe a bad flag.
- Sources: https://global.espn.com/nfl/story/_/id/44490561/sources-nfl-owners-ok-kickoff-ot-replay-rule-changes, https://www.foxsports.com/stories/nfl/nfl-replay-review-expansion-what-fouls-can-challenged-2025
- In game: new

### NCAA replay [Proposed — new] (filled 2026-12-11)
- Aliases: college replay
- Definition: A booth replay official can stop play to review.
- Components: Only if there's reasonable evidence of an error, the play is reviewable, and the change would matter competitively. Reviewable: sideline, goal line, end zone, completions, fumbles, touchdowns, runner down, clock. Most fouls aren't, except illegal forward passes, too many players and some kick and handoff calls. Targeting must be confirmed by replay. Since 2025 rulings are announced only as "upheld" or "overturned". 2026: coaches get two challenges (third if one wins). After a review the play clock is normally 25; after a review that follows the two-minute timeout in the 2nd or 4th quarter, the play clock freezes when replay stops the game, restarts on the ready signal, and resets to 10 if frozen under 10.
- Purpose / weak against: College mode.
- Sources: https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/2026PRMFB_2026RuleChanges.pdf, https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football, https://en.wikipedia.org/wiki/Targeting_(gridiron_football)
- In game: new

---

## Coin toss

### Receive or kick [Proposed — In game: "receive", "kick"] (filled 2026-12-11)
- Aliases: first privilege
- Definition: The toss winner can take the kickoff or kick off.
- Components: NFL rule 4-2: toss at midfield no more than three minutes before kickoff; the visiting captain calls it. "Unless the winner of the toss defers his choice to the second half, he must choose one of two privileges, and the loser is given the other." NCAA 3-1-1: toss at midfield about three minutes before the start, visiting captain calls; the winner picks (1) which team kicks off, (2) which goal to defend, or (3) defer to the second half; the opponent takes whichever of (1) or (2) remains. Up to four captains per team; leaving the area between the nine-yard marks and the sideline during the toss is 5 yards from the succeeding spot.
- Purpose / weak against: Pregame choice.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.sdcfoa.org/ncaa/rule-3-periods-time-factors-and-substitutions-1/college-3-1-1
- In game: `receive`, `kick` (exact match)

### Defend a goal [Proposed — In game: "defend_goal"]
- Aliases: choice of goal
- Definition: The other privilege: which end the team defends.
- Components: Used to take a wind or sun edge. If the winner picks a goal, the loser chooses receive or kick.
- Purpose / weak against: Weather-aware choice.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: `defend_goal` (exact match)

### Defer [Proposed — In game: "defer"] (filled 2026-12-11)
- Aliases: defer to the second half
- Definition: The winner postpones its choice to the second half.
- Components: The loser then chooses for the first half. In the second half, the team that deferred must pick between receive/kick and choice of goal. NCAA 3-1-1 works the same way: after the opponent's choice the deferring winner takes the remaining first-half option, then chooses first in the second half. NFL overtime: no deferral; the OT toss winner must kick, receive or pick a goal (PFT, 2026).
- Purpose / weak against: Common modern choice to get the second-half kickoff.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.sdcfoa.org/ncaa/rule-3-periods-time-factors-and-substitutions-1/college-3-1-1, https://nbcsports.com/nfl/profootballtalk/rumor-mill/news/patrick-mahomes-tried-to-take-advantage-when-colts-captain-didnt-know-ot-coin-toss-rule
- In game: `defer` (exact match)

### Second-half choice [Proposed — new]
- Aliases: none found
- Definition: The pregame toss loser normally chooses first in the second half.
- Components: Exceptions when a team lost its options or the winner deferred. Captains tell the referee just before the half starts.
- Purpose / weak against: Rule engine state.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: new

### Overtime coin toss [Proposed — new] (filled 2026-12-11)
- Aliases: none found
- Definition: A new toss at midfield before overtime.
- Components: NFL: the visiting captain calls; the winner must kick, receive or pick a goal, with no deferral (PFT, September 2026). In playoff OT, the toss loser chooses at the third period; after four periods there's another toss. NCAA: the winner chooses offense, defense or end of field; the loser gets the remaining choice and first choice in even-numbered extra periods.
- Purpose / weak against: OT state.
- Sources: https://nbcsports.com/nfl/profootballtalk/rumor-mill/news/patrick-mahomes-tried-to-take-advantage-when-colts-captain-didnt-know-ot-coin-toss-rule, https://ncaaorg.s3.amazonaws.com/championships/sports/football/rules/PRMFB_RulesBook.pdf, https://www.espn.com/nfl/story/_/id/39111637, https://www.nbcsports.com/nfl/profootballtalk/news/2025-nfl-overtime-rules-how-does-it-work-rule-changes-for-2025-season-explained, https://africa.espn.com/college-football/story/_/id/39111711/what-ncaa-college-football-rules
- In game: new

---

## Clock rules

### Ten-second runoff [Proposed — In game: "Runoff (10-second runoff)"] (filled 2026-12-11)
- Aliases: 10-second runoff
- Definition: Officials take 10 seconds off the game clock when the offense stops the clock with certain fouls late in a half.
- Components: NFL rule 4-7 (2024 text): after the two-minute warning, for dead-ball fouls that stop the clock, intentional grounding, illegal forward pass, backward pass out of bounds, or spiking/throwing the ball after the down, committed by the offense while time is in. The offense can use a timeout instead. The defense can decline the runoff and keep the yardage, but declining the yardage also declines the runoff. If 10 seconds or less remain, the half ends. Replay: 4-7-4, after the two-minute warning a reversal whose correct ruling would not have stopped the clock means a 10-second runoff; neither team can decline it, but either can use a timeout to prevent it. 4-7-2: an illegal substitution during a dead ball with time in after the two-minute warning adds a runoff. 4-7-3: in the last 40 seconds, a defensive time-saving foul ends the half unless the defense has timeouts or the offense chooses to start the clock on the snap. Re-read of the 2024 text confirms the window is "after the two-minute warning of either half" (Wikipedia's "last minute" is out of date or describes an older rule). NCAA (since 2011, after the 2010 Music City Bowl): last minute of each half, fouls by either team; the penalized team can use a timeout.
- Purpose / weak against: Stops cheap clock stops at the end of halves.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Ten-second_runoff
- In game: Runoff (exact match)

### Play clock (40 / 25) [Proposed — new]
- Aliases: 40-second clock, 25-second clock
- Definition: Time to snap the ball: 40 seconds from the end of the previous play, or 25 seconds from the referee's whistle after administrative stoppages.
- Components: 25 applies after a change of possession, a charged timeout, the two-minute warning, the end of a period, and similar stoppages, even if the 40 is already running.
- Purpose / weak against: Tempo modes (hurry-up vs milk) work inside this.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: new

### Game clock and periods [Proposed — new]
- Aliases: none found
- Definition: Four 15-minute quarters; NFL halftime is 13 minutes.
- Components: Three timeouts per half. The clock stops on incomplete passes, out of bounds, the ball dead at a goal line, a down with a foul, a change of possession, free kicks and fair catches.
- Purpose / weak against: Base clock model.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: new

### Clock restart on ready-for-play vs snap [Proposed — new]
- Aliases: winding the clock
- Definition: After a runner goes out of bounds, the clock usually restarts on the ready-for-play signal.
- Components: It starts on the snap instead after a change of possession, after the first-half two-minute warning, and inside the last five minutes of the second half. After a timeout, it starts on the snap.
- Purpose / weak against: Key for late-game clock management.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: new

### Two-minute warning [Proposed — new]
- Aliases: none found
- Definition: An automatic timeout after the last down before two minutes remain in the second and fourth quarters.
- Components: Triggers the 25-second play clock. Replay switches to booth-only, the 10-second runoff and excess-timeout rules kick in.
- Purpose / weak against: State flag for many late rules.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Replay_review_in_gridiron_football
- In game: new

### Actions that conserve time (clock management rules) [Proposed — new]
- Aliases: time-saving acts
- Definition: A team may not save time after the two-minute warning through certain acts; the 10-second runoff and the 12-3-3 clock-manipulation foul enforce this.
- Components: NFL time penalty under 4-7-1. Intentional fouls to manipulate the clock: 15 yards and clock restored (12-3-3).
- Purpose / weak against: Ties `clock_manipulation` and runoff together.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.nfl.com/news/2025-rulebook-part-2
- In game: close to `clock_manipulation` and Runoff

---

## Nonstandard game names

1. **`spot`:** The real term is "spot of foul" ("spot foul" in broadcasts). "Spot" alone is ambiguous with "previous spot", "succeeding spot" and "dead-ball spot". Suggest `spot_of_foul`.
2. **`end_of_kick`:** Officials' shorthand for postscrimmage-kick (PSK) enforcement; the NFL rule term is "post-possession foul". Acceptable but not the NFL's wording.
3. **`modified_first_possession`:** The common term is "modified sudden death" (NFL.com, ESPN). Not a standard name.
4. **`both_possess`:** No official short name; ESPN and PFT describe it as "both teams guaranteed a possession". Fine as an internal key.
5. **`alternating`:** College OT is usually just "college overtime" or described as possessions from the 25. "Alternating" fits the shootout stage best (teams alternate two-point tries). Fine as an internal key.
6. **`three_and_one`:** A standard officials' term (also "all-but-one"); the NCAA rulebook calls it the "Three-and-One Principle". The NFL rulebook speaks of the basic spot instead.
7. **`defend_goal`:** The NFL rule says "choice of goal". Close enough.
---

---

## Uncertain

1. **NFL rule text for Rules 14, 15, 16 still not read (still unsourced after a second search).** All NFL rulebook PDFs tried (2014, 2023, 2024, 2026) are cut at 120,000 characters by the fetcher, inside Rule 5; the 2026 PDF host can't be downloaded directly here, and operations.nfl.com has no per-rule HTML pages. Enforcement, replay and overtime entries still rest on the 2026 penalty tables, rule explainers and press.
2. **Three-and-one and end-of-kick (filled):** both now sourced to the 2026 NCAA rulebook's definitions. The NFL's own enforcement article (14-1) was not read; the NFL uses "basic spot" and "post-possession foul".
3. **15-vs-5 offsetting exception (partly filled):** sourced to a rule explainer that cites NFL 14-5-1 in the 2026 book, not to the rule text itself.
4. **NFL overtime coin toss deferral (partly filled):** PFT's report on a September 2026 game says deferral is pregame-only; PFT's 2026 playoff explainer lists "defer" among OT options. The entries treat OT deferral as not allowed; rule 16-1 not read.
5. **Sudden-death end date:** ESPN says 1974–2010; PFT says modified rules started in the 2010 playoffs and the 2012 regular season. Both are reported in the entry.
6. **10-second runoff trigger window (filled):** the 2024 text says after the two-minute warning; Wikipedia's "last minute" doesn't match it.
7. **Still not covered:** the NFL's own reviewable/non-reviewable list (Rule 15-3) beyond press and Wikipedia; NFL half-the-distance text (14-1) (still unsourced after a second search). The NCAA's enforcement rules (Rule 10) and full overtime rule (3-1-3) are beyond the part of its rulebook a fetch can reach; the overtime entry uses the rulebook's definitions plus press.
8. **NCAA scoring on an untimed down:** the rule page read (3-2-3-a) gives the extension triggers and try rulings but no separate sentence on scoring; the entry assumes a score on the untimed down counts like any other.
