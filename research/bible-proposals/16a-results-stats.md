# Play results and stats — research for bible [Proposed]
Researched 2026-12-11. Counts: Pass outcomes 10 · Play events 26 · Ball-in-air contests 8 · Official box score categories 23 · Advanced and charting stats 14 · Nonstandard game names 13 notes · Uncertain section 11 notes. Second round (gap fill) 2026-12-11: changed or new entries end their heading with "(filled 2026-12-11)". Player archetypes are in 16b-player-archetypes.md.
Scope: what can happen on a play, how it's recorded, and the stat lines built from it. Play kinds (pass, run, punt, kneel, spike as calls) are in category 13; kick results (touchback, fair catch, muff on kicks) also appear in category 14.

Notes on sources: every URL below was fetched and read for this file. The two most official sources are the NCAA Football Statisticians' Manual (ncaa.org PDF) and an NFL club stats package from static.clubs.nfl.com (Saints), plus the 2024 NFL Rulebook and NFL Football Operations glossary. Pro Football Reference (stats from official NFL Gamebooks and Sportradar charting), ESPN's stat glossary, PFF, NFL Next Gen Stats and SumerSports cover charting stats. Charting stats (pressures, missed tackles, drops, etc.) are not official: each charting company defines them its own way, and that's flagged. The NCAA manual PDF was read in parts; a few NCAA items (QB hurry, passes defended) weren't in the readable parts and are flagged. NFL and NCAA differ on sacks: NFL counts sack yards against team passing, NCAA charges them to the passer's rushing. Coaching sources write about players as "he"; this file uses "the player".

---

## Pass outcomes

### Completion [Proposed — In game: "complete"]
- Aliases: complete pass, completed pass, catch, reception (receiver side), Cmp/COM
- Definition: A forward pass legally caught by an eligible offensive receiver, who can then try to run with it.
- Components: Near the sideline or end line the catch counts only if the receiver keeps control and gets both feet in bounds (NFL) or one foot (college). Yards on a completion are credited to both passer and receiver (NCAA). NFL rule: a catch is made when an inbounds player secures possession of a pass in flight.
- Purpose / weak against: Base success outcome of a pass. Feeds completion %, passer rating, receptions and receiving yards.
- Sources: https://en.wikipedia.org/wiki/Forward_pass, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: complete (standard term is "completion"; fine as a state name)

### Incomplete pass [Proposed — In game: "incomplete"]
- Aliases: incompletion, incomplete
- Definition: A forward pass that no player legally catches. The ball is dead when it hits the ground and goes back to the previous line of scrimmage for the next down.
- Components: Counts as a pass attempt. Includes drops, breakups, throwaways and overthrows. A spike is a team pass attempt in NCAA stats, not the passer's.
- Purpose / weak against: Costs a down but no yards. Stops the game clock (rule detail in category 15).
- Sources: https://en.wikipedia.org/wiki/Forward_pass, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: incomplete

### Interception [Proposed — In game: "interception" (also play event "Interception")]
- Aliases: pick, INT, picked off
- Definition: A forward pass caught by a defender before it touches the ground. The defense gains possession at once and can return it.
- Components: Recorded for both the passer (INT thrown) and the defender (INT made). A pass tipped or bobbled by a receiver and then caught by a defender is still an interception thrown. An intercepted lateral is scored as a fumble. Return yards run from the catch point to where the ball is dead; an end-zone interception downed for a touchback is 0 yards (NCAA).
- Purpose / weak against: A turnover. Passer rating and NCAA efficiency both subtract for interceptions.
- Sources: https://en.wikipedia.org/wiki/Interception, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: interception

### Sack [Proposed — In game: "Sack" (play event)]
- Aliases: QB sack, sacked, Sk
- Definition: The passer is tackled behind the line of scrimmage before throwing a forward pass. A QB who meant to run and is tackled for a loss is a tackle for loss, not a sack.
- Components: NFL: sack yards come off team passing, not the QB's own passing line; a sack for zero yards is allowed. NCAA: sack yards are charged as rushing loss to the passer. Two defenders who share a sack each get a half sack. Sacks have been an official NFL individual stat since 1982. NCAA credits a solo tackle with each sack.
- Purpose / weak against: Loss of yards and a down without a throw. Sack% = sacks / (attempts + sacks).
- Sources: https://en.wikipedia.org/wiki/Sack_(American_football), https://www.pro-football-reference.com/about/glossary.htm, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: Sack

### Coverage sack [Proposed — In game: "coverage sack"] (filled 2026-12-11)
- Aliases: none found in an official source (informal broadcast and analyst term)
- Definition: A sack that comes because the QB can't find an open receiver and holds the ball, rather than because a rusher beat a blocker quickly. Officially it is just a sack.
- Components: Analysts tie it to time in the pocket. PFF: coverage's job is to make the QB hold the ball longer, and holding it longer raises sack risk. PFF also counts some pressures as the QB's own fault "through holding on for the ball too long, hesitating on his first read". PFR charts "pocket time" (seconds from snap to throw or pocket collapse).
- Purpose / weak against: Credits coverage, not the rush. No league threshold separates it from a "pressure sack". PFF's "The Overrated Sack": its grading rewards "sacks that come under three seconds" more, because a slow sack is "not entirely down to the pass rusher" and may come from the passer holding the ball or from coverage leaving no one open; it also discounts "handed-out" sacks (unblocked, flushed into a rusher, chase-downs). PFF titles a data study "coverage sacks" but defines no cutoff.
- Sources: https://pff.com/news/the-overrated-sack, https://www.pff.com/news/nfl-pff-data-study-how-hits-coverage-sacks-and-other-pressure-affect-nfl-offenses, https://www.pff.com/news/pro-pff-data-study-coverage-vs-pass-rush-revisited, https://www.pff.com/news/nfl-pff-signature-stat-spotlight-quarterback-pressures, https://www.pro-football-reference.com/about/advanced_stats.htm
- In game: coverage sack (nonstandard as a stat; see Nonstandard and Uncertain)

### Throwaway [Proposed — In game: "Throwaway" (play event)]
- Aliases: throw it away, throwing the ball away
- Definition: The QB throws an intentional incompletion to avoid a sack or loss.
- Components: Legal only if the passer is outside the tackle box (pocket) and the ball reaches the line of scrimmage (NFL and NCAA). Otherwise it is intentional grounding: loss of down plus 10 yards from the line (NFL) or the spot of the pass (NCAA), and a safety if thrown from the end zone. NCAA stats charge grounding as a rush and a loss, not a pass attempt.
- Purpose / weak against: Trades a down for no lost yards. Recorded as an incomplete pass when legal.
- Sources: https://en.wikipedia.org/wiki/Intentional_grounding, https://en.wikipedia.org/wiki/Forward_pass, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: Throwaway

### Scramble [Proposed — In game: "Scramble" (play event)]
- Aliases: QB scramble, escape
- Definition: On a called pass play, the QB runs out of the pocket to avoid a sack, either to buy time to throw or to run.
- Components: Charted separately from designed QB runs (PFR/Sportradar). If the QB runs past the line it is a rush in the box score. Leaving the tackle box also makes a throwaway legal.
- Purpose / weak against: Beats a collapsing pocket and man coverage with backs turned. Exposes the QB to hits.
- Sources: https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://www.pro-football-reference.com/about/advanced_stats.htm, https://en.wikipedia.org/wiki/Quarterback
- In game: Scramble

### Designed QB run [Proposed — new]
- Aliases: QB run, QB draw, QB keep, QB sneak (short-yardage form)
- Definition: A called run by the quarterback, as opposed to a scramble off a pass play.
- Components: Recorded as a rush. A QB sneak is the QB diving forward behind the line for a small gain. Read-option keeps are covered under QB keep.
- Purpose / weak against: Adds a blocker-count advantage, since the QB is a runner the defense must account for.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://en.wikipedia.org/wiki/Quarterback
- In game: new as an outcome (close to "Keep"; run kinds are in category 10/13)

### QB kneel [Proposed — new (play kind "kneel" is in category 13)]
- Aliases: kneel-down, victory formation, take a knee
- Definition: The QB puts a knee down right after the snap to end the play and keep the clock running.
- Components: Ball is dead when the kneel is made (NFL "gives himself up"). Recorded as a rush for a small loss, usually 1–2 yards. NCAA scores it as a team rush, not an individual one.
- Purpose / weak against: Runs out the clock with no turnover risk. Only useful when the clock can be drained.
- Sources: https://en.wikipedia.org/wiki/Quarterback_kneel, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary
- In game: new here (category 13 lists kneel as a play kind)

### Spike [Proposed — new (play kind "spike" is in category 13)]
- Aliases: clock spike
- Definition: The QB throws the ball straight into the ground right after the snap to stop the clock.
- Components: Allowed as an exception to intentional grounding when done immediately after a direct snap. Costs a down. NCAA charges it to the team as a pass attempt, not to the passer.
- Purpose / weak against: Stops the clock without a timeout. Wastes a down.
- Sources: https://en.wikipedia.org/wiki/Intentional_grounding, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: new here (category 13)

---

## Play events

### Snap [Proposed — In game: "Snap"]
- Aliases: hike, center exchange
- Definition: The handoff or pass from the center that starts a play from scrimmage.
- Components: Under center (hand to hand) or shotgun/pistol (short toss). A "wild" snap the QB can't play is a fumble; NCAA gives no sack if the QB just falls on it.
- Purpose / weak against: Starts the down and the play clock logic.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: Snap

### Play fake [Proposed — In game: "PlayFake"]
- Aliases: play-action, PA, fake handoff, bootleg (QB fakes then rolls out)
- Definition: The QB fakes a handoff (or a throw) to freeze defenders before passing.
- Components: Bootleg: QB fakes the handoff one way and moves the other. Fake types are in category 09.
- Purpose / weak against: Pulls linebackers and safeties toward the run. Costs time with the QB's back to the defense.
- Sources: https://en.wikipedia.org/wiki/Glossary_of_American_football_terms
- In game: PlayFake

### Handoff [Proposed — In game: "Handoff"]
- Aliases: hand-off, give
- Definition: A player, usually the QB, hands the ball to a teammate, most often the running back.
- Components: A successful handoff is not a fumble by rule; a dropped exchange is.
- Purpose / weak against: Starts a run. Exchanges can be fumbled.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf
- In game: Handoff

### QB keep [Proposed — In game: "Keep"]
- Aliases: keep, keeper, pull (coaching slang), give-or-keep
- Definition: On a read option the QB reads one unblocked defender and keeps the ball instead of handing off.
- Components: If the read defender crashes inside, the QB fakes the handoff and runs outside; if the defender stays outside or covers the QB, the QB gives. Recorded as a QB rush.
- Purpose / weak against: Makes the read defender wrong either way. Exposes the QB to hits.
- Sources: https://en.wikipedia.org/wiki/Read_option
- In game: Keep

### Pressure (hurry and hit) [Proposed — In game: "Pressure"]
- Aliases: QB pressure, hurry, QB hit, knockdown
- Definition: A rusher affects the QB before the throw: rushes the throw, moves the QB off the spot, or hits the QB.
- Components: PFR/Sportradar: pressures = hurries + QB hits + sack plays. Hurry = QB forced to throw early or chased out of the pocket. Hit = QB hits the ground after the throw (not a sack). NGS: "a pass-rush play where the rusher affects the quarterback before the pass is thrown"; older NGS rule was a rusher within 2 yards at the throw or 1.5 yards at any time. QB hits appear in NFL Gamebooks (PFR has them from 2006).
- Purpose / weak against: Most common form of pass rush success (hurries far outnumber sacks). Not an official NCAA/NFL box-score line except QB hits.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability, https://sports-reference.com/blog/2018/10/new-defensive-stats-added-to-pro-football-reference, https://en.wikipedia.org/wiki/Sack_(American_football)
- In game: Pressure

### Unblocked rusher [Proposed — In game: "Unblocked"]
- Aliases: free rusher, unblocked pressure, free pressure
- Definition: A rusher who reaches the QB without being blocked.
- Components: PFF lists three causes: defensive design (stunts that swap rushers), blitz disguise/overloads the offense fails to pick up, and offensive errors or a protection that leaves a man free. PFF's allowed-pressure reports exclude unblocked pressures.
- Purpose / weak against: Fastest route to a sack. Answered by hot routes and correct protection calls (category 08).
- Sources: https://www.pff.com/news/unblocked-pressure-defense, https://www.pff.com/news/nfl-pff-signature-stat-spotlight-quarterback-pressures
- In game: Unblocked

### Throw (forward pass) [Proposed — In game: "Throw"]
- Aliases: pass, forward pass, release, attempt
- Definition: An offensive player, usually the QB, throws the ball toward the opponent's goal.
- Components: Rule: forward if the ball first moves or first touches something nearer the opponent's goal than the release spot; otherwise backward (lateral), which is a live loose ball if dropped. Ends in completion, incompletion or interception.
- Purpose / weak against: Starts the ball-in-air phase. Throw types are in category 09.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary
- In game: Throw

### Catch [Proposed — In game: "Catch"]
- Aliases: reception, secure, completion (offense) or interception (defense)
- Definition: An inbounds player secures possession of a pass, kick or fumble in flight.
- Components: The NFL glossary: a catch is a pass completed (offense) or intercepted (defense). Feet-in-bounds rule: two feet NFL, one foot college.
- Purpose / weak against: Ends the ball-in-air phase. Contests at the catch point are in the next section.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://en.wikipedia.org/wiki/Forward_pass
- In game: Catch

### Drop [Proposed — In game: "Drop"]
- Aliases: dropped pass, drop rate
- Definition: A catchable pass the receiver fails to catch.
- Components: Charting stat, not official. PFR/Sportradar: "receptions missed on balls given a reasonable ... effort." PFF drop rate compares drops to catchable targets. Recorded officially as an incomplete pass.
- Purpose / weak against: Separates receiver error from QB error.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.pff.com/news/pro-pff-signature-statistics-a-glossary
- In game: Drop

### Pass breakup / pass defended [Proposed — In game: "BreakUp"]
- Aliases: PBU, PD, pass defensed, pass deflection
- Definition: A defender touches the pass and causes an incompletion.
- Components: ESPN PD: "incomplete passes caused by a defender's contact with the ball." NCAA credits a pass breakup to the defender who deflects the pass. NFL Gamebooks record passes defended (PFR has full data from 1999); an interception also counts as a pass defended in common use, though no fetched source states the rule.
- Purpose / weak against: Main coverage box-score stat besides interceptions.
- Sources: https://www.espn.com/nfl/statistics/glossary.html, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://sports-reference.com/blog/2018/10/new-defensive-stats-added-to-pro-football-reference
- In game: BreakUp (standard terms are "pass breakup" or "pass defended")

### Tipped / batted pass [Proposed — In game: "Tipped", "tipped/batted"]
- Aliases: tip, deflection, batted ball, batted at the line
- Definition: A pass touched in flight, by a defender or receiver, that stays live. A bat is an intentional strike of the ball with the hand or arm.
- Components: NFL Rule 3-3 defines a bat. A tipped pass caught by a defender is still an interception thrown by the passer. Defensive linemen sometimes catch balls tipped at the line.
- Purpose / weak against: Turns a throw into a loose ball in the air; can become a breakup or an interception.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Interception
- In game: Tipped (play event); also ball play "tipped/batted"

### Pick-six [Proposed — new]
- Aliases: interception return touchdown, pick-two (on a conversion try)
- Definition: An interception returned for a touchdown.
- Components: Counts as an INT and a defensive (return) touchdown. Returning an intercepted conversion try scores a defensive two.
- Purpose / weak against: Biggest swing play in passing.
- Sources: https://en.wikipedia.org/wiki/Interception, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms
- In game: new (could be a derived event of Interception + Touchdown)

### Fumble [Proposed — In game: "Fumble"]
- Aliases: fumble, loose ball, fumbles lost (Lst)
- Definition: A player with possession loses the ball before being downed, scoring or going out of bounds, by any act other than a pass, handoff or legal kick.
- Components: The ball is live and either team can recover and advance. A fumble is credited to the last player who had it. Box scores show fumbles and fumbles lost. A fumble forward out of the opponent's end zone is a touchback for the defense. Intercepted backward passes and incomplete pitches are scored as fumbles (NCAA).
- Purpose / weak against: Turnover risk on any carry or catch.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Fumble, https://www.espn.com/nfl/statistics/glossary.html, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: Fumble

### Forced fumble [Proposed — new]
- Aliases: FF, strip, punch-out, "Peanut Punch"
- Definition: The defender who causes the fumble gets credit for forcing it.
- Components: Methods: grab or punch the ball, or hit it with the helmet ("tackling the ball"). Peanut Punch: square up the carrier, control them with one hand, jab the ball with the other. NCAA credits the forced fumble to the defender who causes it.
- Purpose / weak against: Creates turnovers; a punch attempt can lose the tackle.
- Sources: https://en.wikipedia.org/wiki/Fumble, https://www.espn.com/nfl/story/_/id/17114030/the-art-charles-tillman-peanut-punch-nfl-chicago-bears-carolina-panthers, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: new as event (box score lists "forced fumbles")

### Fumble recovery [Proposed — In game: "Recovery"]
- Aliases: FR, recovery, scoop and score (returned for TD)
- Definition: A player gains possession of a fumbled ball.
- Components: Box scores count recoveries of own and opponent fumbles. NCAA records a fumble return only if the ball is returned for yardage, not merely fallen on. An opponent recovery is a fumble lost, also on fourth down.
- Purpose / weak against: Decides whether a fumble is a turnover.
- Sources: https://en.wikipedia.org/wiki/Fumble, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://www.pro-football-reference.com/about/glossary.htm
- In game: Recovery (standard is "fumble recovery")

### Muff [Proposed — new (kick result "muff" is in category 14)]
- Aliases: muffed punt, muffed kick
- Definition: A player touches a loose ball while trying and failing to gain possession.
- Components: A muff is not possession, so it is not a fumble. Most common on punts and kickoffs. A fair-catch returner is charged with a return only if they muff the kick (NCAA).
- Purpose / weak against: Live-ball turnover risk on kicks.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/glossary-terms-list/muff, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://en.wikipedia.org/wiki/Fumble
- In game: new here (category 14)

### Touchdown [Proposed — In game: "Touchdown"]
- Aliases: TD, score
- Definition: Six points, scored when any part of the ball, legally held by an inbounds player, is on, above or behind the opponent's goal line.
- Components: Followed by a try: kick (extra point) or two-point conversion. Box scores split TDs into rushing, passing and returns.
- Purpose / weak against: Main scoring event.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf
- In game: Touchdown

### Safety [Proposed — new]
- Aliases: safety (score), SAF
- Definition: Two points for the defense when the ball is dead in the offense's possession on or behind its own goal line, with the offense supplying the impetus.
- Components: Common causes: a sack or tackle in the end zone, intentional grounding from the end zone, some offensive fouls in the end zone. The scoring column "SAF" appears in NFL stats.
- Purpose / weak against: Scores two and gives the scoring team the ball back on the safety kick (category 14).
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://en.wikipedia.org/wiki/Intentional_grounding
- In game: new (not in the event list; needed as a result)

### Slide [Proposed — In game: "Slide"]
- Aliases: QB slide, feet-first slide, giving himself up
- Definition: A runner declares themselves down by sliding feet first; the ball is dead the instant they touch the ground with anything but hands or feet.
- Components: A head-first dive is not giving up, so the play stays live. Officials judge where the runner gave themselves up for the spot.
- Purpose / weak against: Protects the QB from hits at the cost of extra yards.
- Sources: https://www.commanders.com/news/confusion-remains-on-slide-dive-rule-11284997
- In game: Slide

### Out of bounds [Proposed — In game: "OutOfBounds"]
- Aliases: OOB, pushed out, ran out
- Definition: A player is out when touching a boundary line or anything on or beyond it. A ball carrier going out ends the play.
- Components: The ball in possession is out when the runner is out or the ball touches the boundary. NFL Ops glossary counts forcing a runner out of bounds as a tackle.
- Purpose / weak against: Stops the clock (rules in category 15). Runners use it late in halves.
- Sources: https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary
- In game: OutOfBounds

### Tackle [Proposed — In game: "Tackle"]
- Aliases: solo tackle, Tkl, stop
- Definition: A defender forces the ball carrier to the ground or out of bounds.
- Components: NCAA: one solo tackle per play, for the player who stops the carrier "solely or primarily"; no tackle if the carrier slips without contact; tackles on kick coverage and by offensive players after turnovers count.
- Purpose / weak against: Ends the play. Contact outcomes are in category 12.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms
- In game: Tackle

### Assisted tackle [Proposed — new (box score "assists")]
- Aliases: assist, Ast, shared tackle
- Definition: Two defenders contribute equally to a stop; both get an assist and neither gets a solo.
- Components: Total tackles = solo + assisted. Shared TFLs and sacks count half to each player.
- Purpose / weak against: Credits gang tackling.
- Sources: https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://www.pro-football-reference.com/about/glossary.htm
- In game: close to box-score "assists"

### Down by contact [Proposed — new]
- Aliases: downed, contact
- Definition: A ball carrier is down when touched by an opponent and any part of the body other than hands or feet hits the ground (NFL).
- Components: In the NFL a runner who falls untouched is not down and can still get up, and a ball lost then is a fumble. A runner who kneels or gives up is down without contact.
- Purpose / weak against: Decides fumble vs. dead ball.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://en.wikipedia.org/wiki/Fumble
- In game: new (relevant to category 12 postures "Fell", "GotUp")

### First down [Proposed — In game: "FirstDown"]
- Aliases: move the chains, 1st down
- Definition: Gaining the line to gain resets the downs to first down.
- Components: Box scores split first downs into rushing, passing and penalty. NCAA also counts a scoring play from scrimmage that starts 10+ yards out, and not a play that ends with lost possession.
- Purpose / weak against: Drive progress unit; feeds third-down conversion rates.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: FirstDown

### Red zone trip [Proposed — new (situation "red_zone" is in category 13)] (filled 2026-12-11)
- Aliases: red zone possession, red zone attempt
- Definition: A possession that reaches the opponent's 20-yard line or closer.
- Components: NCAA: the red zone is the 20 yards between goal line and 20; once an offense reaches the 20 it counts as a red zone possession even for one play, including overtime. Red zone TD% = TDs / trips.
- Purpose / weak against: Measures finishing drives. Not in the NFL club stats package read for this file. Wikipedia's red zone article: "the area of the field between the 20-yard line and the goal line", applied the same way in the NFL and NCAA; how the NFL counts an attempt wasn't found.
- Sources: https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://en.wikipedia.org/wiki/Red_zone_(gridiron_football)
- In game: new as a stat

### Turnover on downs [Proposed — new]
- Aliases: TOD, failed fourth down
- Definition: A team uses its four downs without a first down or score and gives the ball to the other team at the spot.
- Components: NCAA notes a fourth-down fumble recovered by the opponent is a fumble lost, not a turnover on downs.
- Purpose / weak against: Cost of going for it on fourth down (category 13).
- Sources: https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: new

---

## Ball-in-air contests

### Contested catch [Proposed — In game: "contested catch"]
- Aliases: contested target, contested catch rate, catch in traffic
- Definition: A pass where the defender is in range and contests the ball at the catch point.
- Components: PFF charts contested targets and the share caught (e.g. 13 of 20 = 65.0%). Charting stat only.
- Purpose / weak against: Shows receivers who win without separation. Low-percentage throw for most.
- Sources: https://www.pff.com/news/pro-ranking-the-nfls-top-receivers-in-contested-catch-situations, https://en.wikipedia.org/wiki/Wide_receiver
- In game: contested catch

### 50-50 ball / jump ball [Proposed — new] (filled 2026-12-11)
- Aliases: 50-50 ball, jump ball, Hail Mary (end-of-half version)
- Definition: A throw that receiver and defender have an even chance to catch, usually a high or deep ball both go up for.
- Components: PFF calls them "those proverbial '50-50' balls" when introducing contested catches. A Hail Mary is a long throw to a group of receivers near the end zone. DBs in phase are coached to high-point the ball. STACK's receiver piece calls the jump ball "one of the biggest weapons in an elite wide receiver's repertoire" that can "result in a big play or draw a defensive pass interference penalty"; the receiver must time the jump to catch it "at its highest point", or the defender tips or picks it.
- Purpose / weak against: Favours the bigger, better-timed jumper. No rulebook or stat definition exists; it is coaching and broadcast language.
- Sources: https://www.pff.com/news/pro-ranking-the-nfls-top-receivers-in-contested-catch-situations, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://blogs.usafootball.com/blog/5006/how-to-coach-defensive-backs-to-play-the-deep-ball, https://www.stack.com/?p=183942
- In game: new (close to "contested catch")

### Jumped route [Proposed — In game: "jumped route"]
- Aliases: jump the route, keying the three-step, clueing the QB
- Definition: A defender reads the QB's drop and breaks on the throw before or as the receiver breaks.
- Components: NFL.com: the corner plays about 8 yards off, takes a slow first step reading the drop, then breaks on the throw at the break point. Targets slants, hitches, quick outs, bubble screens.
- Purpose / weak against: Produces interceptions on quick game. Beaten by double moves (stop-and-go, slant-and-go, out-and-up).
- Sources: https://www.nfl.com/news/aqib-talib-among-dbs-using-potent-technique-to-generate-picks-0ap3000000562963
- In game: jumped route

### Undercut [Proposed — new]
- Aliases: undercutting the route, jump in front
- Definition: The defender gets in front of the receiver and reaches the ball first.
- Components: Often done by a corner on a corner route when a safety gives deep help.
- Purpose / weak against: Interception or breakup if it works; if the defender misses, the receiver is open with room to run.
- Sources: https://fourvertsfootball.com/what-is-undercutting-a-route-in-football/
- In game: new (close to "jumped route")

### Playing through the hands (swipe / rake) [Proposed — In game: "swipe/PBU"]
- Aliases: breaking the glass, rake, swipe, play the hands
- Definition: A trailing defender who can't see the ball plays up through the receiver's hands as they rise, knocking the ball out.
- Components: USA Football: when out of phase, don't look back; drive the near arm through the receiver's hands ("breaking the glass"). When in phase, look to the sky and attack the ball at its highest point. Result is usually a pass breakup.
- Purpose / weak against: Defends deep balls without turning to find the ball. Early contact draws pass interference (category 15).
- Sources: https://blogs.usafootball.com/blog/5006/how-to-coach-defensive-backs-to-play-the-deep-ball, https://www.espn.com/nfl/statistics/glossary.html
- In game: swipe/PBU ("swipe" and "rake" weren't found as terms in fetched sources)

### Ball jarred loose [Proposed — In game: "hit knocked loose"]
- Aliases: dislodge, jar it loose, separate the hands
- Definition: A defender hits the receiver at the catch point so the ball comes out before a catch is secured.
- Components: If the receiver never secured possession it is an incomplete pass (and a breakup for the defender); if they had, it can be a fumble. USA Football describes a defender who "separated the hands and jarred the ball loose".
- Purpose / weak against: Wins when the defender is a step late. Risk of hits on defenseless receivers (category 15).
- Sources: https://blogs.usafootball.com/blog/5006/how-to-coach-defensive-backs-to-play-the-deep-ball, https://operations.nfl.com/media/24emxacq/2024-nfl-rulebook.pdf, https://www.espn.com/nfl/statistics/glossary.html
- In game: hit knocked loose (nonstandard wording)

### High-point [Proposed — new]
- Aliases: attack the ball at its highest point
- Definition: Catching or playing the ball at the top of the jump, before the opponent can.
- Components: USA Football coaches DBs in phase to "attack the ball at the highest point" to beat the receiver to it.
- Purpose / weak against: Decides most jump balls.
- Sources: https://blogs.usafootball.com/blog/5006/how-to-coach-defensive-backs-to-play-the-deep-ball
- In game: new

### Hands team [Proposed — new (special teams unit)]
- Aliases: hands unit
- Definition: A kick-return unit of sure-handed players, mostly wide receivers, used to recover an expected onside kick.
- Components: A special-teams personnel group, not a ball-in-air contest.
- Purpose / weak against: Against onside kicks (category 14).
- Sources: https://en.wikipedia.org/wiki/Glossary_of_American_football_terms
- In game: new (belongs with category 14 units)

---

## Official box score categories

### Passing line [Proposed — In game: "passing" (box score)]
- Aliases: C/ATT (or ATT-COMP), YDS, TD, INT, SACK/YDS LOST, LONG, RATING
- Definition: The passer's stat line.
- Components: NFL club stats header: ATT COMP YDS COMP% YDS/ATT TD TD% INT INT% LONG SAC/LST RATING. ESPN adds SYD (sack yards lost). In NCAA, passing yards are gross and sacks count as rushing.
- Purpose / weak against: Standard QB summary.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.espn.com/nfl/statistics/glossary.html, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: passing

### NFL passer rating [Proposed — new]
- Aliases: QB rating, RATE, RAT
- Definition: NFL efficiency rating from completions, yards, TDs and INTs per attempt; adopted 1973; max 158.3.
- Components: Four parts, each held between 0 and 2.375: (Cmp% − 30) × 0.05; (Y/A − 3) × 0.25; TD% × 0.2; 2.375 − INT% × 0.25. Sum ÷ 6 × 100. Max needs 77.5% completions, 12.5 Y/A, 11.875% TDs, no INTs.
- Purpose / weak against: Ignores sacks, runs and context (ESPN's QBR, 0–100, tries to add those).
- Sources: https://profootballhof.com/news/nfl-s-passer-rating, https://en.wikipedia.org/wiki/Passer_rating
- In game: new

### NCAA passing efficiency [Proposed — new]
- Aliases: pass efficiency rating
- Definition: College passer rating with no caps.
- Components: The manual sums yards per attempt × 8.4, completion %, TD% × 3.3, and subtracts INT% × 2 (the same as (8.4 × yards + 330 × TD + 100 × completions − 200 × INT) ÷ attempts). Range from −731.6 to 1,261.6.
- Purpose / weak against: Same blind spots as NFL rating.
- Sources: https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://en.wikipedia.org/wiki/Passer_rating
- In game: new

### Rushing line [Proposed — In game: "rushing" (box score)]
- Aliases: ATT/CAR, YDS, AVG, LONG, TD, FUM/LST
- Definition: A runner's stat line.
- Components: NFL header: ATT YDS AVG LONG TD. Yards are net; losses go to the carrier whatever the cause (NCAA). NCAA charges sack yards and grounding to the QB's rushing; kneels are team rushes.
- Purpose / weak against: Standard runner summary.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://www.espn.com/nfl/statistics/glossary.html
- In game: rushing

### Receiving line [Proposed — In game: "receiving" (box score)]
- Aliases: REC, TGT, YDS, AVG, LONG, TD, YAC
- Definition: A pass catcher's stat line.
- Components: NFL header: REC YDS AVG LONG TD (no targets in the official club package). Targets: passes thrown to the player per play-by-play (PFR). A receiver who laterals after a catch keeps yards only to the lateral point (NCAA). YAC = receiving yards − air yards (PFR).
- Purpose / weak against: Targets and YAC come from play-by-play or charting, not the official line.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.pro-football-reference.com/about/glossary.htm, https://www.pro-football-reference.com/about/advanced_stats.htm, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: receiving

### Yards from scrimmage, total offense, all-purpose [Proposed — new]
- Aliases: YScm, total offense, all-purpose yards, APY
- Definition: Combined yardage totals.
- Components: Yards from scrimmage = rushing + receiving. NCAA total offense = rushing + passing. All-purpose = rushing + receiving + all returns (no passing).
- Purpose / weak against: Summaries for versatile players.
- Sources: https://www.pro-football-reference.com/about/glossary.htm, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://www.espn.com/nfl/statistics/glossary.html
- In game: new

### Tackles: solo, assisted, total [Proposed — In game: "tackles", "assists"]
- Aliases: TOT, SOLO, AST, combined tackles
- Definition: Total tackles = solo + assisted.
- Components: NFL tackle data comes from Gamebooks (PFR: "unofficial, but they come from official documents"), split since 1994. NCAA rules in the Tackle entries above.
- Purpose / weak against: Volume stat; favours players near the ball.
- Sources: https://www.espn.com/nfl/statistics/glossary.html, https://sports-reference.com/blog/2018/10/new-defensive-stats-added-to-pro-football-reference, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: tackles, assists

### Tackle for loss [Proposed — new] (filled 2026-12-11)
- Aliases: TFL, TLOSS, stuff
- Definition: A tackle behind the line of scrimmage that loses yards. A stop exactly at the line is not a TFL.
- Components: NCAA total TFL = solo TFL + ½ assisted TFL, with yards split on assisted. NCAA manual, Section 16 Art. 3: "Tackles behind the line of scrimmage resulting in lost yardage". NCAA counts a sack as a TFL too: its worked example credits one play as "a solo pass sack, a solo tackle, and a solo tackle for loss of eight yards", and an NCAA clarification quoted by SIS says "There can be no pass sack (or tackle for loss) without loss of yardage." ESPN's TLOSS excludes sacks. So: NCAA rule = sacks included; ESPN's NFL listing = excluded.
- Purpose / weak against: Rewards backfield disruption.
- Sources: https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://www.sportsinfosolutions.com/2023/08/07/when-a-sack-isnt-a-sack-revisited, https://www.espn.com/nfl/statistics/glossary.html, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms
- In game: new (not in game's box score list)

### Sacks (defense) [Proposed — In game: "sacks" (box score)]
- Aliases: Sk, SACK, half sack
- Definition: Sacks credited to defenders; shared sacks count ½ each.
- Components: Official NFL stat since 1982. NCAA total sacks = solo + ½ assisted. See Sack above.
- Purpose / weak against: Main pass-rush stat.
- Sources: https://www.pro-football-reference.com/about/glossary.htm, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://en.wikipedia.org/wiki/Sack_(American_football)
- In game: sacks

### QB hits [Proposed — new] (filled 2026-12-11)
- Aliases: QBH, hits, knockdowns
- Definition: Times a defender knocks the passer to the ground on a pass play, not counting sacks.
- Components: In NFL Gamebooks (PFR carries them from 2006). PFR/Sportradar: QB hits the ground after the throw. PFF: "'Hits' in official parlance are something of a misnomer — they actually mean 'knockdowns'", and its own rule is "A hit is recorded when the quarterback is knocked to the ground." PFF also charts a "hit-as-thrown": contact as the ball is released that disrupts the throw, which need not put the QB down.
- Purpose / weak against: Pressure that doesn't reach a sack. Contact that doesn't floor the QB isn't a hit.
- Sources: https://sports-reference.com/blog/2018/10/new-defensive-stats-added-to-pro-football-reference, https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.pff.com/news/nfl-pff-data-study-how-hits-coverage-sacks-and-other-pressure-affect-nfl-offenses, https://pff.com/news/nfl-quarterback-hits-contact-data
- In game: new (close to "pressures")

### Passes defended [Proposed — In game: "PBUs"]
- Aliases: PD, pass breakups, PBU
- Definition: Incompletions caused by a defender's contact with the ball.
- Components: See Pass breakup entry. NFL Gamebook stat (PFR full from 1999); NCAA credits pass breakups.
- Purpose / weak against: Coverage production.
- Sources: https://www.espn.com/nfl/statistics/glossary.html, https://sports-reference.com/blog/2018/10/new-defensive-stats-added-to-pro-football-reference
- In game: PBUs

### Interceptions (defense) [Proposed — In game: "INTs"]
- Aliases: INT, YDS, AVG, LONG, TD
- Definition: Passes intercepted by the defender, with return yards.
- Components: NFL header: INT YDS AVG LONG TD.
- Purpose / weak against: Ball-hawk production.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.espn.com/nfl/statistics/glossary.html
- In game: INTs

### Forced fumbles and fumble recoveries [Proposed — In game: "forced fumbles"]
- Aliases: FF, FR
- Definition: Fumbles a defender caused; fumbles a player recovered.
- Components: ESPN lists FF; NFL league tables list recoveries of opponent fumbles (REC YARDS AVG LONG TD). PFR notes FF is still being filled in historically.
- Purpose / weak against: Turnover creation.
- Sources: https://www.espn.com/nfl/statistics/glossary.html, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.pro-football-reference.com/about/glossary.htm
- In game: forced fumbles (FR not listed in game)

### Blocked kicks [Proposed — new]
- Aliases: BK, BLK
- Definition: Punts and field goals blocked by the defender.
- Components: ESPN counts punts and FG attempts. NCAA: a blocked punt is charged to "Team" as a punt for zero yards; a blocked FG is charged to the kicker unless a snap or hold error caused it.
- Purpose / weak against: Special teams defense.
- Sources: https://www.espn.com/nfl/statistics/glossary.html, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: new (game has "punts ... blocked")

### Field goals by distance [Proposed — In game: "FG by distance"]
- Aliases: FGM-FGA, <20 / 20-29 / 30-39 / 40-49 / 50+
- Definition: Made and attempted field goals by distance band.
- Components: NFL club stats header: FIELD GOALS <20 20-29 30-39 40-49 50+ TOT. Distance = kick spot to goal line + 10 yards end zone (holder about 7–8 yards behind the line). Missed FG: NFL ball to defense at the spot of the kick; NCAA at the line of scrimmage (or the 20).
- Purpose / weak against: Kicker range profile.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://en.wikipedia.org/wiki/Field_goal, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: FG by distance (NFL's lowest band is "<20", i.e. 0–19)

### Extra points and two-point conversions [Proposed — In game: "XP"]
- Aliases: XPM-XPA, PAT, XPK, XP2, 2PM
- Definition: Kicked tries made/attempted and two-point tries made.
- Components: NFL kick snapped from the 15 since 2015; NCAA from the 3. NCAA counts a two-point run or pass as a PAT attempt, not a rush or pass. NFL scoring columns: XPK, XP2.
- Purpose / weak against: Try decisions (category 13).
- Sources: https://en.wikipedia.org/wiki/Field_goal, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.pro-football-reference.com/about/glossary.htm
- In game: XP

### Punting line [Proposed — In game: "punts (net, inside 20, touchbacks, blocked)"]
- Aliases: TOT YDS AVG NET TB IN20 LONG BLK
- Definition: The punter's stat line.
- Components: Gross distance: line of scrimmage to where the receiving team gains/loses possession or the ball is downed/out. Net average = (gross yards − return yards − 20 × touchbacks) ÷ punts. Inside 20 counts punts ending inside the 20; a touchback is not an inside-20. Blocked punts count in total punts.
- Purpose / weak against: Field-position value of the punter.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.espn.com/nfl/statistics/glossary.html, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: punts (net, inside 20, touchbacks, blocked)

### Kick and punt returns [Proposed — In game: "returns"]
- Aliases: RET, YDS, AVG, LONG, TD
- Definition: Return attempts and yards for kickoffs and punts.
- Components: Only kicks the receiving team tries to return count. Measured from where the returner gained or lost possession (NCAA).
- Purpose / weak against: Return game value.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://www.espn.com/nfl/statistics/glossary.html, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: returns

### Fair catches [Proposed — In game: "fair catches"]
- Aliases: FC
- Definition: Punts caught after the returner signals by raising one arm; no advance allowed, no contact allowed.
- Components: In the NFL punt-return header (RET FC YDS ...). Not charged as a return unless muffed (NCAA).
- Purpose / weak against: Safe possession, no return yards.
- Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: fair catches

### Third- and fourth-down efficiency [Proposed — new]
- Aliases: 3rd downs (made-att), 4th downs, third-down conversion rate
- Definition: Conversions to a first down or TD on third (and fourth) down plays.
- Components: NFL team stats list "3rd Downs" and "4th Downs". NCAA: third-down efficiency counts rushing or passing conversions; penalty first downs on third down are not attempts.
- Purpose / weak against: Drive sustainability.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf
- In game: new

### Time of possession [Proposed — new]
- Aliases: TOP, possession time
- Definition: Game time a team has the ball.
- Components: NCAA: regulation only (no overtime); a team's time starts at its first offensive snap, and the receiving team's at the kickoff. NFL club package shows average possession per 60 minutes.
- Purpose / weak against: Shows ball control; often misread as a cause of winning.
- Sources: https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf
- In game: new

### Penalties [Proposed — new (foul list is category 15)]
- Aliases: PENALTIES/YARDS
- Definition: Number of accepted penalties and yards.
- Components: NCAA: record the actual distance lost by penalty; yards on plays nullified by penalty don't count. Penalty first downs are tracked.
- Purpose / weak against: Discipline stat.
- Sources: https://s3.amazonaws.com/fs.ncaa.org/Docs/stats/Stats_Manuals/Football.pdf, https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf
- In game: new

### Team yardage and turnovers [Proposed — new]
- Aliases: total net yards, net yards rushing/passing, gross yards, sacked/yards lost, fumbles/lost, had intercepted
- Definition: Team totals in the NFL stats package.
- Components: Net passing = gross passing − sack yards (NFL). Turnovers = interceptions thrown + fumbles lost.
- Purpose / weak against: Team-level summary.
- Sources: https://static.clubs.nfl.com/image/upload/saints/opognabvudlvnnaowrxx.pdf, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary
- In game: new

---

## Advanced and charting stats

### Pressure rate [Proposed — In game: "pressures" (box score)]
- Aliases: pressures, pressure %, pressure rate allowed
- Definition: Pressures (hurries, hits, sacks) divided by dropbacks.
- Components: SumerSports formula; PFR pressures = hurries + knockdowns + sack plays; NGS uses a probability model. Each charter differs.
- Purpose / weak against: Better than sacks alone for rushers and blockers. Not official.
- Sources: https://sumersports.com/football-analytics-definitions/, https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability
- In game: pressures

### Blitzes faced / blitz rate [Proposed — new]
- Aliases: Blitzed, Bltz
- Definition: Times the QB faced five or more rushers or a DB rush (PFR).
- Components: Also credited per defender as blitzes brought.
- Purpose / weak against: Context for pressure and sack stats.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm
- In game: new

### Missed tackles [Proposed — In game: "missed tackles"]
- Aliases: MTkl, missed tackle %, tackling efficiency
- Definition: A defender "should have reasonably brought down the ball carrier but failed to do so" (PFR/Sportradar).
- Components: PFF tackling efficiency compares missed tackles to tackle attempts. Charting only.
- Purpose / weak against: Tackling quality.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.pff.com/news/pro-pff-signature-statistics-a-glossary
- In game: missed tackles

### Broken tackles [Proposed — new]
- Aliases: BrkTkl, missed tackles forced, avoided tackles
- Definition: Times a runner does something significant to get past or through a defender (PFR), on runs or after catches.
- Components: PFF counts "missed tackles forced" by the carrier.
- Purpose / weak against: Elusiveness/power of carriers.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.pff.com/news/pro-pff-signature-statistics-a-glossary
- In game: new

### Yards before / after contact [Proposed — new]
- Aliases: YBC, YAC (contact), YACon
- Definition: Yards gained before and after the first defender's contact.
- Components: YBC = rushing yards − yards after contact (SumerSports). Separates blocking from running.
- Purpose / weak against: Charting only.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms, https://sumersports.com/football-analytics-definitions/
- In game: new

### Yards after catch [Proposed — new]
- Aliases: YAC
- Definition: Yards the receiver gains after the catch, measured from the catch point.
- Components: PFR: receiving yards − air yards (fumble yards after the catch not included).
- Purpose / weak against: Shows run-after-catch ability vs. depth of throw.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://sumersports.com/football-analytics-definitions/, https://en.wikipedia.org/wiki/Glossary_of_American_football_terms
- In game: new

### Air yards [Proposed — new]
- Aliases: IAY (intended air yards), CAY (completed air yards)
- Definition: How far the pass travels in the air past the line of scrimmage.
- Components: IAY counts all attempts; CAY counts completions only.
- Purpose / weak against: Separates QB/receiver depth from YAC.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm
- In game: new

### Average depth of target [Proposed — new]
- Aliases: ADOT, aDOT, DADOT (as defender)
- Definition: Average air distance of targeted passes.
- Components: Total depth of target ÷ targets (or attempts).
- Purpose / weak against: Aggressiveness of a passer or role of a receiver.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://sumersports.com/football-analytics-definitions/, https://www.patriots.com/news/a-guide-to-modern-football-analytics-for-beginners
- In game: new

### On-target and bad throws [Proposed — new]
- Aliases: OnTgt%, Bad%
- Definition: On-target = would have hit the intended receiver; bad throw = not catchable with normal effort (PFR/Sportradar).
- Components: Charting only.
- Purpose / weak against: Accuracy apart from drops.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm
- In game: new

### Pocket time / time to pressure [Proposed — new]
- Aliases: PktTime, time to throw, time to pressure
- Definition: Seconds from snap to throw or pocket collapse (PFR); NGS time to pressure = snap to first moment of pressure.
- Components: PFF splits quick passes (under 2.5 s) from longer-developing ones.
- Purpose / weak against: Separates quick-game QBs from holders.
- Sources: https://www.pro-football-reference.com/about/advanced_stats.htm, https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability, https://www.pff.com/news/pro-pff-signature-statistics-a-glossary
- In game: new

### Expected points added [Proposed — new]
- Aliases: EPA, EPA/play, expected points (EP)
- Definition: Change in expected points from before to after a play, using down, distance and field position.
- Components: EP = estimated point value at the start of a play (PFR). EPA/play = total EPA ÷ plays (SumerSports).
- Purpose / weak against: Context-aware value of a play. Model-dependent.
- Sources: https://www.pro-football-reference.com/about/glossary.htm, https://sumersports.com/football-analytics-definitions/, https://www.patriots.com/news/a-guide-to-modern-football-analytics-for-beginners
- In game: new

### Success rate [Proposed — new]
- Aliases: SR
- Definition: Share of plays counted as successful for down and distance.
- Components: Football Outsiders thresholds (via Patriots.com): 40% of needed yards on first down, 60% on second, 100% on third/fourth. SumerSports instead uses EPA > 0. PFF "stops" are the defensive mirror (under 40%/50% on 1st/2nd, no conversion on 3rd/4th).
- Purpose / weak against: Consistency measure; two definitions in use.
- Sources: https://www.patriots.com/news/a-guide-to-modern-football-analytics-for-beginners, https://sumersports.com/football-analytics-definitions/, https://www.pff.com/news/pro-pff-signature-statistics-a-glossary
- In game: new

### Completion percentage over expected [Proposed — new]
- Aliases: CPOE
- Definition: Actual completion % minus a model's expected completion %, using field position, down, distance, air yards, location and pressure.
- Components: Model stat (NGS and others).
- Purpose / weak against: Accuracy adjusted for difficulty.
- Sources: https://www.patriots.com/news/a-guide-to-modern-football-analytics-for-beginners
- In game: new

### Snap counts [Proposed — In game: "snaps" (box score)] (filled 2026-12-11)
- Aliases: snaps, snap share, Off./Def./ST snaps, snap %
- Definition: How many plays a player was on the field for, split into offensive, defensive and special teams snaps, each with a percentage.
- Components: Sports Reference: snap counts "are broken out into offensive, defensive, and special teams snaps"; the percentage uses only games the player appeared in on player pages, and all team snaps for the season on team pages. PFR's team table columns: Off. Num / Off. Pct / Def. Num / Def. Pct / ST Num / ST Pct (e.g. a starting QB at 1099 offensive snaps, 96.91%). PFR carries them from 2012 and labels them "unofficial".
- Purpose / weak against: Shows playing time and role (starter, rotation, special-teamer). Neither page says whether snaps on penalty-nullified plays count.
- Sources: https://faq.sports-reference.com/portal/en/kb/articles/player-snap-counts, https://www.pro-football-reference.com/teams/tam/2025-snap-counts.htm
- In game: snaps (charting-style stat; not in the official club stats package)

---

## Nonstandard game names

- **complete.** Standard noun is "completion"; "complete" is fine as a state.
- **coverage sack.** Informal analyst term, not an official stat or charted category in any fetched source. Officially a sack. Keep as a flavour tag on Sack, not a separate outcome.
- **BreakUp / PBUs / swipe/PBU.** Standard: "pass breakup" (NCAA, PBU) and "passes defended/defensed" (NFL Gamebook, PD). "Swipe" wasn't found; coaching terms are "play through the hands" / "breaking the glass". Suggest "PassBreakup" and box-score "PD".
- **Keep.** Standard as "keep" in read-option descriptions; also called "keeper".
- **Recovery.** Standard is "fumble recovery".
- **Unblocked.** Real usage is "unblocked rusher/pressure" or "free rusher".
- **Tipped.** Real terms separate "tipped/deflected" (any touch) from "batted" (intentional strike, NFL Rule 3-3, usually at the line).
- **hit knocked loose.** Real wording is "jarred loose" / "dislodged"; stat is a pass breakup if no catch was made, a forced fumble if it was.
- **assists.** Standard as "AST"; full term "assisted tackles".
- **pressures, missed tackles.** Real stats but charting-only (PFR/Sportradar, PFF, NGS), not official box score.
- **snaps.** Standard as "snap counts" (Off./Def./ST, number and %). PFR calls them unofficial; they're not in the official NFL club stats package read for this file.
- **FG by distance.** NFL's lowest band is printed "<20" (the brief's "0–19").
- **OutOfBounds, FirstDown, PlayFake.** Standard ("out of bounds", "first down", "play fake/play-action").

## Uncertain

- **Coverage sack** still has no charting definition or time cutoff (still unsourced after a second search). PFF's sack-grading article and a PFF study title are the closest; SIS's sack article doesn't use the term.
- **NCAA QB hurries and passes defended** still weren't in the readable parts of the NCAA manual (still unsourced after a second search): the fetch tool reads only its first ~120,000 characters, which end inside Section 16 (defensive stats). NCAA pass breakups are confirmed.
- **TFL and sacks:** settled for NCAA (sacks count as TFLs). ESPN's NFL TLOSS excludes them. Pick one rule per ruleset.
- **Interception counted in passes defended:** still not stated in a fetched source (still unsourced after a second search); PFR's PD leader page and glossary don't define PD.
- **NFL red zone and goal-to-go:** the 2026 NFL rulebook text read (Rules 1–5 and start of 6) uses neither term. Wikipedia says the red zone is the same in NFL and NCAA; the NFL's own attempt-counting rule is still unsourced after a second search. Goal-to-go is in 12-tackling-schemes-playcalling.md.
- **Pressure definitions differ** by charter (PFR/Sportradar sum, NGS probability > 75%, PFF charting). No single standard.
- **Success rate** has two definitions (yard thresholds vs. EPA > 0).
- **Swipe / rake** weren't found as terms. "50-50 ball" and "jump ball" are now sourced only as coaching language (PFF, STACK); no formal definition exists.
- **Batted-pass rules** (eligibility after a touch, illegal bat penalty) are in category 15; only the Rule 3-3 definition was read here.
- **NFL QB hit:** the Gamebook's own written definition still wasn't read (still unsourced after a second search). PFF says official "hits" mean knockdowns, which matches PFR's charting.
- **Snap counts** on penalty plays: neither PFR page says whether they count.
